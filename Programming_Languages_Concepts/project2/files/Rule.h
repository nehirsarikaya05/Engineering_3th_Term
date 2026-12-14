#pragma once
#include <string>
#include "Expr.h"
#include <stdexcept>

struct RuleResult {
    enum Status { RULE_TRUE, RULE_FALSE, RULE_ERROR };
    Status status = RULE_FALSE;
    std::string error;
    bool has_computed = false;
    double computed = 0.0;
};

// Rule = isim + ifade agaci + aksiyon etiketi
class Rule {
    std::string name_;
    ExprPtr expr_;
    std::string action_;
public:
    Rule(std::string name, ExprPtr expr, std::string action)
        : name_(std::move(name)), expr_(std::move(expr)), action_(std::move(action)) {}

    const std::string& name() const { return name_; }
    const std::string& action() const { return action_; }
    std::string expr_string() const { return expr_->to_string(); }

    // Yukleme sirasinda cagrilir: yapi + tip hatalari burada yakalanir.
    void validate() const {
        if (!expr_) throw std::runtime_error("Malformed rule: empty expression");
        expr_->validate();
        if (expr_->result_type() != Value::BOOL)
            throw std::runtime_error("Rule expression must be boolean but is " +
                                     std::string(Value::type_name(expr_->result_type())));
    }

    // Hicbir hata disari sizmaz; sonuc RuleResult icinde doner.
    RuleResult check(const Context& ctx) const {
        RuleResult r;
        try {
            r.status = expr_->evaluate(ctx).as_bool() ? RuleResult::RULE_TRUE : RuleResult::RULE_FALSE;
            if (const Expr* part = expr_->computed_part()) {
                r.computed = part->evaluate(ctx).as_number();
                r.has_computed = true;
            }
        } catch (const DivisionByZeroError&) {
            r.status = RuleResult::RULE_ERROR;
            r.error = "Division by zero in expression " + expr_->to_string();
        } catch (const std::exception& e) {
            r.status = RuleResult::RULE_ERROR;
            r.error = e.what();
        }
        return r;
    }
};
