#pragma once
#include <cmath>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>

#include "Context.h"
#include "Value.h"

// 3.5 -> "3.5", 70 -> "70.0"
inline std::string format_number(double v) {
    std::ostringstream os;
    os << std::setprecision(15) << v;
    std::string s = os.str();
    if (s.find_first_of(".eEn") == std::string::npos) s += ".0";
    return s;
}

// ===================== Abstract base (Composite'in "Component"i) =====================
class Expr {
public:
    virtual ~Expr() = default;

    virtual Value evaluate(const Context& ctx) const = 0;   // recursive hesaplama
    virtual std::string to_string() const = 0;              // infix gosterim
    virtual void validate() const = 0;                      // yapi + statik tip kontrolu (hata -> throw)

    // Statik tip: validate() bunu kullanarak yanlis tip kullanimini evaluate'den ONCE yakalar.
    virtual Value::Type result_type() const = 0;

    // Rule'un "Computed: x" yazdirabilmesi icin polimorfik kancalar (tip kontrolu / dynamic_cast yok).
    virtual bool is_arithmetic() const { return false; }
    virtual const Expr* computed_part() const { return nullptr; }
};
using ExprPtr = std::unique_ptr<Expr>;

// ============================== 1) Leaf ifadeler ==============================
class NumberLiteral : public Expr {
    double v_;
    bool as_int_;      // kaynakta "60" gibi tam sayi olarak yazildiysa "60", "70.0" ise "70.0" yazdir
public:
    explicit NumberLiteral(double v, bool as_int = false) : v_(v), as_int_(as_int) {}
    Value evaluate(const Context&) const override { return Value::number(v_); }
    std::string to_string() const override {
        std::string s = format_number(v_);
        if (as_int_ && s.size() > 2 && s.compare(s.size() - 2, 2, ".0") == 0) s.resize(s.size() - 2);
        return s;
    }
    void validate() const override {}
    Value::Type result_type() const override { return Value::NUMBER; }
};

class BoolLiteral : public Expr {
    bool v_;
public:
    explicit BoolLiteral(bool v) : v_(v) {}
    Value evaluate(const Context&) const override { return Value::boolean(v_); }
    std::string to_string() const override { return v_ ? "TRUE" : "FALSE"; }
    void validate() const override {}
    Value::Type result_type() const override { return Value::BOOL; }
};

class VariableExpr : public Expr {
    std::string name_;
public:
    explicit VariableExpr(std::string n) : name_(std::move(n)) {}
    Value evaluate(const Context& ctx) const override { return Value::number(ctx.get(name_)); }
    std::string to_string() const override { return name_; }
    void validate() const override {
        if (name_.empty()) throw std::runtime_error("Malformed expression: empty variable name");
    }
    Value::Type result_type() const override { return Value::NUMBER; }   // Context sayi tutar
};

// ============================ Ortak ikili (binary) taban ============================
class BinaryExpr : public Expr {
protected:
    ExprPtr left_, right_;
    std::string symbol_;

    BinaryExpr(ExprPtr l, ExprPtr r, std::string sym)
        : left_(std::move(l)), right_(std::move(r)), symbol_(std::move(sym)) {}

    virtual Value::Type operand_type() const = 0;   // cocuklardan beklenen tip

public:
    std::string to_string() const override {
        return "(" + left_->to_string() + " " + symbol_ + " " + right_->to_string() + ")";
    }

    void validate() const override {
        if (!left_ || !right_)
            throw std::runtime_error("Malformed expression: missing operand for '" + symbol_ + "'");
        left_->validate();
        right_->validate();
        for (const Expr* c : {left_.get(), right_.get()}) {
            if (c->result_type() != operand_type())
                throw std::runtime_error(
                    std::string("Type mismatch: operator '") + symbol_ + "' expects " +
                    Value::type_name(operand_type()) + " operands but got " +
                    Value::type_name(c->result_type()) + " in " + to_string());
        }
    }
};

// ============================ 2) Aritmetik (Template Method) ============================
class ArithmeticExpr : public BinaryExpr {
protected:
    using BinaryExpr::BinaryExpr;
    virtual double apply(double l, double r) const = 0;
    Value::Type operand_type() const override { return Value::NUMBER; }
public:
    Value evaluate(const Context& ctx) const override {
        double l = left_->evaluate(ctx).as_number();
        double r = right_->evaluate(ctx).as_number();
        return Value::number(apply(l, r));
    }
    Value::Type result_type() const override { return Value::NUMBER; }
    bool is_arithmetic() const override { return true; }
};

class AddExpr : public ArithmeticExpr {
public:
    AddExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "+") {}
protected:
    double apply(double l, double r) const override { return l + r; }
};
class SubExpr : public ArithmeticExpr {
public:
    SubExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "-") {}
protected:
    double apply(double l, double r) const override { return l - r; }
};
class MulExpr : public ArithmeticExpr {
public:
    MulExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "*") {}
protected:
    double apply(double l, double r) const override { return l * r; }
};
class DivExpr : public ArithmeticExpr {
public:
    DivExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "/") {}
protected:
    double apply(double l, double r) const override {
        if (r == 0.0) throw DivisionByZeroError();     // sifira bolme korumasi
        return l / r;
    }
};

// ============================ 3) Karsilastirma & Mantiksal ============================
class CompareExpr : public BinaryExpr {
public:
    enum Op { EQ, NE, LT, LE, GT, GE };
private:
    Op op_;
    static const char* sym(Op o) {
        switch (o) {
            case EQ: return "=="; case NE: return "!="; case LT: return "<";
            case LE: return "<="; case GT: return ">";  default: return ">=";
        }
    }
protected:
    Value::Type operand_type() const override { return Value::NUMBER; }
public:
    CompareExpr(Op op, ExprPtr l, ExprPtr r)
        : BinaryExpr(std::move(l), std::move(r), sym(op)), op_(op) {}

    Value evaluate(const Context& ctx) const override {
        double l = left_->evaluate(ctx).as_number();
        double r = right_->evaluate(ctx).as_number();
        bool res = false;
        switch (op_) {
            case EQ: res = std::fabs(l - r) < 1e-9; break;
            case NE: res = std::fabs(l - r) >= 1e-9; break;
            case LT: res = l <  r; break;
            case LE: res = l <= r; break;
            case GT: res = l >  r; break;
            case GE: res = l >= r; break;
        }
        return Value::boolean(res);
    }
    Value::Type result_type() const override { return Value::BOOL; }
    // Sol taraf aritmetikse Rule "Computed: ..." gosterebilir.
    const Expr* computed_part() const override {
        return (left_ && left_->is_arithmetic()) ? left_.get() : nullptr;
    }
};

class AndExpr : public BinaryExpr {
protected:
    Value::Type operand_type() const override { return Value::BOOL; }
public:
    AndExpr(ExprPtr l, ExprPtr r) : BinaryExpr(std::move(l), std::move(r), "AND") {}
    Value evaluate(const Context& ctx) const override {
        if (!left_->evaluate(ctx).as_bool()) return Value::boolean(false);   // SHORT-CIRCUIT
        return Value::boolean(right_->evaluate(ctx).as_bool());
    }
    Value::Type result_type() const override { return Value::BOOL; }
};

class OrExpr : public BinaryExpr {
protected:
    Value::Type operand_type() const override { return Value::BOOL; }
public:
    OrExpr(ExprPtr l, ExprPtr r) : BinaryExpr(std::move(l), std::move(r), "OR") {}
    Value evaluate(const Context& ctx) const override {
        if (left_->evaluate(ctx).as_bool()) return Value::boolean(true);     // SHORT-CIRCUIT
        return Value::boolean(right_->evaluate(ctx).as_bool());
    }
    Value::Type result_type() const override { return Value::BOOL; }
};

class NotExpr : public Expr {
    ExprPtr child_;
public:
    explicit NotExpr(ExprPtr c) : child_(std::move(c)) {}
    Value evaluate(const Context& ctx) const override {
        return Value::boolean(!child_->evaluate(ctx).as_bool());
    }
    std::string to_string() const override { return "(NOT " + child_->to_string() + ")"; }
    void validate() const override {
        if (!child_) throw std::runtime_error("Malformed expression: missing operand for 'NOT'");
        child_->validate();
        if (child_->result_type() != Value::BOOL)
            throw std::runtime_error(std::string("Type mismatch: operator 'NOT' expects boolean operand but got ") +
                                     Value::type_name(child_->result_type()) + " in " + to_string());
    }
    Value::Type result_type() const override { return Value::BOOL; }
};
