#pragma once
#include <cmath>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>

#include "Context.h"

////
class DivisionByZeroError : public std::runtime_error { /// runtime_error sınıfından miras aldık 
public:
    DivisionByZeroError() : std::runtime_error("Division by zero") {}  //// polimorfik kimlik kazandırdık
};                                                                       

///////// DEĞERI TUTAN ANA SINIF ////////
class Value {
public:
    enum Type { NUMBER, BOOL };     /// Value ENUM tutacak

private:
    Type type_;
    double num_;
    bool b_;
    
    // constructor private, bildiğin def __init__ mantığı
    Value(Type t, double n, bool b) : type_(t), num_(n), b_(b) {}

public:
    static Value number(double n) { return Value(NUMBER, n, false); }  /// örnek 2.7 geldi NUMBER tipini verdik rastgele bool verdik 
    static Value boolean(bool b)  { return Value(BOOL, 0.0, b); }  /// BOOL tipini enumdan, Double'ı boş koyduk ve boolean değeri

    /// olay şu number ve boolean değeri AYNI ANDA tutabilicem. Ve bool için double değere erişmeyi engelledik.. 

    static const char* type_name(Type t) {                //// string basıcı fonksiyon
        return (t == NUMBER) ? "number" : "boolean";      //// number veya boolean diye str değer döndürür
    }

    ///// enum'a bakıp type döndürecek (kullanılmayan is_number/is_bool kaldırıldı)

    double as_number() const {
        if (type_ != NUMBER)
            throw std::runtime_error("Type mismatch: expected number"); /// TYPE'IM number değilse throw 
        return num_;
    }

    bool as_bool() const {
        if (type_ != BOOL)
            throw std::runtime_error("Type mismatch: expected boolean");  //// TYPE'ım bool değilse throw
        return b_;      /// sonuç olarak class'ım metotlar içerisinde NUMBER ve BOOL tutuyor ancak herkes için hem NUMBER hem BOOL değil
    }                     //// yalnızca BOOL tutabilir ve NUM metotlarına erişimini engelledik.. type check
};

class Expr {
public:
    virtual ~Expr() = default; // alt sınıflar bellekten düzgün silinsin diye zorunlu sanal yıkıcı

    virtual Value evaluate(const Context& ctx) const = 0;   //// dynamic dispatch
    virtual std::string to_string() const = 0;                //// static binding gibi çalışmaz    
    virtual void validate() const = 0;                        //// pointer mantığında ata fonksiyon yerine
    virtual Value::Type result_type() const = 0;              //// alt çocuğu çalıştırır
    virtual bool is_arithmetic() const { return false; }
    virtual const Expr* computed_part() const { return nullptr; }
};

using ExprPtr = std::unique_ptr<Expr>; // C'deki typedef Expr* ExprPtr; yapısının aynısıymış

class BoolLiteral : public Expr {
private:
    bool v_; // struct'ın içindeki asıl veri

public:
    // C'deki init_bool(self, v) fonksiyonunun C++ karşılığı 
    explicit BoolLiteral(bool v) : v_(v) {}

    Value evaluate(const Context&) const override {
        return Value::boolean(v_);
    }

    std::string to_string() const override {
        return v_ ? "TRUE" : "FALSE";
    }

    void validate() const override {}

    Value::Type result_type() const override {
        return Value::BOOL;
    }
};

class NumberLiteral : public Expr {
    private:
        double v_;
        bool as_int_;

    public:
        explicit NumberLiteral(double v, bool as_int = false) : v_(v), as_int_(as_int) {}
        //// explicit NumberLiteral(bool a) : as_int_(a) {}  iki constructor yazılmazmış
        //// ikinci garbage döndürür
         
        Value evaluate(const Context&) const override {
            return Value::number(v_);
        }

        std::string to_string() const override {
            std::ostringstream os;   
            os << std::setprecision(15) << v_;  //// sprintf(buf, "%.15g", v); gibi düşün C 
            std::string s = os.str();
            //// özet FLOAT değeri aldı aynı sprintf'in char array'e string yazması gibi yazdı
            //// en son s değerini nihai "3.5" haline getirdik
            if (!as_int_ && s.find('.') == std::string::npos) {
                s += ".0"; // 70.0 gibi yazıldıysa noktayı koru 
            }
            return s;
        }

        void validate() const override {}

        Value::Type result_type() const override {
            return Value::NUMBER;
        }

};

class VariableExpr : public Expr {
    private: 
        std::string name_;
    
    public:
        explicit VariableExpr(std::string n) : name_(std::move(n)) {}
        Value evaluate(const Context& ctx) const override {
           return Value::number(ctx.get(name_));
        }        

        std::string to_string() const override {
            return name_;
        }
        
        void validate() const override {
            if (name_.empty()){
                throw std::runtime_error("Malformed expression: empty variable name");
            }
        } 

        Value::Type result_type() const override{
            return Value::NUMBER;
        }
};


class BinaryExpr : public Expr {
protected:
    ExprPtr left_, right_;   // mirasçılar erişebilecek, dış fonksiyonlar erişemez
    std::string symbol_;    ///// sol = sağ mantığının değişkenleri

    // miras alan çocuk sınıflar çağırabilsin diye protected
    BinaryExpr(ExprPtr l, ExprPtr r, std::string sym)
        : left_(std::move(l)), right_(std::move(r)), symbol_(std::move(sym)) {}
    ///// move olayı pass by value pass by reference farkı
    //// çocuk sınıf "benim operandlarım NUMBER mı BOOL mu olmalı?" sorusunu yanıtlar
    virtual Value::Type operand_type() const = 0;

public:
    // lefti aldım ve to string metoduyla aldım aritmetik ifadeyi koydum sonraki
    /// değeri yine string koydum,  move(l) sayesinde -> kullanabiliyorum
    std::string to_string() const override {
        return "(" + left_->to_string() + " " + symbol_ + " " + right_->to_string() + ")";
    }

    // Tüm ikili işlemlerin ortak yapı ve statik tip kontrolü
    void validate() const override {
        if (!left_ || !right_) {
            throw std::runtime_error("Malformed expression: missing operand for '" + symbol_ + "'");
        }
        
        // alt ağaçlar doğru mu...
        left_->validate();
        right_->validate();

        if (left_->result_type() != operand_type() || right_->result_type() != operand_type()) {
            throw std::runtime_error(
                "Type mismatch: operator '" + symbol_ + "' expects " +
                Value::type_name(operand_type()) + " operands in " + to_string()
            );
        }
    }
};

// 4 aritmetik islemin ortak ust sinifi 
class ArithmeticExpr : public BinaryExpr {
protected:
    ArithmeticExpr(ExprPtr l, ExprPtr r, std::string sym)
        : BinaryExpr(std::move(l), std::move(r), std::move(sym)) {}

    virtual double apply(double l, double r) const = 0;

    Value::Type operand_type() const override {
        return Value::NUMBER;
    }

public:
    Value evaluate(const Context& ctx) const override {
        double l = left_->evaluate(ctx).as_number();   // once sol cocuk
        double r = right_->evaluate(ctx).as_number();  // sonra sag cocuk
        return Value::number(apply(l, r));
    }

    Value::Type result_type() const override {
        return Value::NUMBER;
    }

    // Rule'un "Computed: x" yazdirmasi icin
    bool is_arithmetic() const override {
        return true;
    }
};

class AddExpr : public ArithmeticExpr {
public:
    AddExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "+") {}
protected:
    double apply(double l, double r) const override {
        return l + r;
    }
};

class SubExpr : public ArithmeticExpr {
public:
    SubExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "-") {}
protected:
    double apply(double l, double r) const override {
        return l - r;
    }
};

class MulExpr : public ArithmeticExpr {
public:
    MulExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "*") {}
protected:
    double apply(double l, double r) const override {
        return l * r;
    }
};

class DivExpr : public ArithmeticExpr {
public:
    DivExpr(ExprPtr l, ExprPtr r) : ArithmeticExpr(std::move(l), std::move(r), "/") {}
protected:
    double apply(double l, double r) const override {
        if (r == 0.0) {
            throw DivisionByZeroError(); // sifira bolme korumasi
        }
        return l / r;
    }
};

class CompareExpr : public BinaryExpr {
public:
    enum Op { EQ, NE, LT, LE, GT, GE };

private:
    Op op_;

    static std::string op_symbol(Op o) {
        if (o == EQ) return "==";
        if (o == NE) return "!=";
        if (o == LT) return "<";
        if (o == LE) return "<=";
        if (o == GT) return ">";
        return ">=";
    }

protected:
    Value::Type operand_type() const override {
        return Value::NUMBER;
    }

public:
    CompareExpr(Op op, ExprPtr l, ExprPtr r)
        : BinaryExpr(std::move(l), std::move(r), op_symbol(op)), op_(op) {}

    Value evaluate(const Context& ctx) const override {
        double l = left_->evaluate(ctx).as_number();
        double r = right_->evaluate(ctx).as_number();

        bool res = false;
        if (op_ == EQ)      res = (std::fabs(l - r) < 1e-9);
        else if (op_ == NE) res = (std::fabs(l - r) >= 1e-9);
        else if (op_ == LT) res = (l < r);
        else if (op_ == LE) res = (l <= r);
        else if (op_ == GT) res = (l > r);
        else                res = (l >= r);

        return Value::boolean(res);
    }

    Value::Type result_type() const override {
        return Value::BOOL;
    }

    // sol taraf aritmetik islemse ara sonucu dondur
    const Expr* computed_part() const override {
        if (left_ != nullptr && left_->is_arithmetic()) {
            return left_.get();
        }
        return nullptr;
    }
};

class AndExpr : public BinaryExpr {
protected:
    Value::Type operand_type() const override {
        return Value::BOOL;
    }

public:
    AndExpr(ExprPtr l, ExprPtr r) : BinaryExpr(std::move(l), std::move(r), "AND") {}

    Value evaluate(const Context& ctx) const override {
        bool left_val = left_->evaluate(ctx).as_bool();
        if (!left_val) {
            return Value::boolean(false); // short-circuit: sag cocuga bakma
        }
        return Value::boolean(right_->evaluate(ctx).as_bool());
    }

    Value::Type result_type() const override {
        return Value::BOOL;
    }
};

class OrExpr : public BinaryExpr {
protected:
    Value::Type operand_type() const override {
        return Value::BOOL;
    }

public:
    OrExpr(ExprPtr l, ExprPtr r) : BinaryExpr(std::move(l), std::move(r), "OR") {}

    Value evaluate(const Context& ctx) const override {
        bool left_val = left_->evaluate(ctx).as_bool();
        if (left_val) {
            return Value::boolean(true); // short-circuit: sag cocuga bakma
        }
        return Value::boolean(right_->evaluate(ctx).as_bool());
    }

    Value::Type result_type() const override {
        return Value::BOOL;
    }
};

class NotExpr : public Expr {
private:
    ExprPtr child_;

public:
    explicit NotExpr(ExprPtr c) : child_(std::move(c)) {}

    Value evaluate(const Context& ctx) const override {
        return Value::boolean(!child_->evaluate(ctx).as_bool());
    }

    std::string to_string() const override {
        return "(NOT " + child_->to_string() + ")";
    }

    void validate() const override {
        if (!child_) {
            throw std::runtime_error("Malformed expression: missing operand for 'NOT'");
        }
        child_->validate();
        if (child_->result_type() != Value::BOOL) {
            throw std::runtime_error(
                "Type mismatch: operator 'NOT' expects boolean operand in " + to_string()
            );
        }
    }

    Value::Type result_type() const override {
        return Value::BOOL;
    }
};
