#pragma once
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <vector>

#include "Expr.h"

struct RuleResult {
    enum Status { RULE_TRUE, RULE_FALSE, RULE_ERROR };
    Status status = RULE_FALSE;
    std::string error;
    bool has_computed = false;
    double computed = 0.0;
};

// Rule = isim + ifade agaci + aksiyon etiketi
class Rule {
    std::string name_, action_;
    ExprPtr expr_;
public:
    Rule(std::string name, ExprPtr expr, std::string action)
        : name_(std::move(name)), action_(std::move(action)), expr_(std::move(expr)) {}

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

// Prefix ifade parseri: OP expr expr | NOT expr | ( expr ) | sayi | TRUE/FALSE | degisken
class ExprParser {
    std::vector<std::string> t_;
    size_t p_ = 0;

    static ExprPtr make_binary(const std::string& op, ExprPtr l, ExprPtr r) {
        if (op == "AND") return std::make_unique<AndExpr>(std::move(l), std::move(r));
        if (op == "OR")  return std::make_unique<OrExpr>(std::move(l), std::move(r));
        if (op == "+")   return std::make_unique<AddExpr>(std::move(l), std::move(r));
        if (op == "-")   return std::make_unique<SubExpr>(std::move(l), std::move(r));
        if (op == "*")   return std::make_unique<MulExpr>(std::move(l), std::move(r));
        if (op == "/")   return std::make_unique<DivExpr>(std::move(l), std::move(r));
        if (op == "==")  return std::make_unique<CompareExpr>(CompareExpr::EQ, std::move(l), std::move(r));
        if (op == "!=")  return std::make_unique<CompareExpr>(CompareExpr::NE, std::move(l), std::move(r));
        if (op == "<")   return std::make_unique<CompareExpr>(CompareExpr::LT, std::move(l), std::move(r));
        if (op == "<=")  return std::make_unique<CompareExpr>(CompareExpr::LE, std::move(l), std::move(r));
        if (op == ">")   return std::make_unique<CompareExpr>(CompareExpr::GT, std::move(l), std::move(r));
        if (op == ">=")  return std::make_unique<CompareExpr>(CompareExpr::GE, std::move(l), std::move(r));
        return nullptr;
    }

    static bool is_binary_op(const std::string& s) {
        static const char* ops[] = {"AND","OR","+","-","*","/","==","!=","<","<=",">",">="};
        for (auto o : ops) if (s == o) return true;
        return false;
    }

    static bool valid_name(const std::string& s) {
        if (s.empty() || !(std::isalpha((unsigned char)s[0]) || s[0] == '_')) return false;
        for (unsigned char c : s) if (!std::isalnum(c) && c != '_') return false;
        return true;
    }

    static ExprPtr parse_atom(const std::string& tok) {
        if (tok == "TRUE")  return std::make_unique<BoolLiteral>(true);
        if (tok == "FALSE") return std::make_unique<BoolLiteral>(false);
        unsigned char c = tok[0];
        if (std::isdigit(c) || c == '-' || c == '+' || c == '.') {
            char* end = nullptr;
            double v = std::strtod(tok.c_str(), &end);
            if (*end != '\0') throw std::runtime_error("Invalid number '" + tok + "'");
            return std::make_unique<NumberLiteral>(v, tok.find_first_of(".eE") == std::string::npos);
        }
        if (valid_name(tok)) return std::make_unique<VariableExpr>(tok);
        throw std::runtime_error("Unexpected token '" + tok + "'");
    }

    ExprPtr parse_expr() {
        if (p_ >= t_.size()) throw std::runtime_error("Unexpected end of expression");
        std::string tok = t_[p_++];
        if (tok == "(") {
            ExprPtr e = parse_expr();
            if (p_ >= t_.size() || t_[p_++] != ")") throw std::runtime_error("Missing ')'");
            return e;
        }
        if (tok == ")") throw std::runtime_error("Unexpected ')'");
        if (tok == "NOT") return std::make_unique<NotExpr>(parse_expr());
        if (is_binary_op(tok)) {
            ExprPtr l = parse_expr(); // sira onemli: ayri satirlarda
            ExprPtr r = parse_expr();
            return make_binary(tok, std::move(l), std::move(r));
        }
        return parse_atom(tok);
    }

public:
    explicit ExprParser(const std::string& text) {
        std::string spaced;
        for (char c : text) spaced += (c == '(' || c == ')') ? std::string(" ") + c + " " : std::string(1, c);
        std::istringstream is(spaced);
        for (std::string tok; is >> tok; ) t_.push_back(tok);
    }

    ExprPtr parse() {
        ExprPtr e = parse_expr();
        if (p_ < t_.size()) throw std::runtime_error("Unexpected token '" + t_[p_] + "' after end of expression");
        return e;
    }

    static bool is_valid_name(const std::string& s) { return valid_name(s); }
};

struct Record {
    std::string id;
    Context ctx;
};

struct LoadResult {
    std::vector<std::unique_ptr<Rule>> rules; // polimorfik koleksiyon
    std::vector<Record> records;
    std::vector<std::string> warnings;
};

inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    return (a == std::string::npos) ? "" : s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

inline std::vector<std::string> split(const std::string& s, char d) {
    std::vector<std::string> out;
    std::istringstream is(s);
    for (std::string cur; std::getline(is, cur, d); ) out.push_back(cur);
    if (!s.empty() && s.back() == d) out.push_back("");
    return out;
}

inline LoadResult load_file(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open input file '" + path + "'");

    LoadResult res;
    enum { NONE, RULES, RECORDS } section = NONE;
    std::string raw;
    int line_no = 0;

    while (std::getline(in, raw)) {
        ++line_no;
        std::string line = trim(raw);
        if (line.empty() || line[0] == '#') continue;
        if (line == "[RULES]")   { section = RULES;   continue; }
        if (line == "[RECORDS]") { section = RECORDS; continue; }

        try {
            if (section == NONE) throw std::runtime_error("Line outside any section ([RULES]/[RECORDS])");
            auto parts = split(line, '|');
            if (section == RULES) {
                if (parts.size() < 2 || parts.size() > 3)
                    throw std::runtime_error("Malformed rule line (expected NAME | EXPRESSION [| ACTION])");
                std::string name = trim(parts[0]);
                if (!ExprParser::is_valid_name(name)) throw std::runtime_error("Invalid rule name '" + name + "'");
                auto rule = std::make_unique<Rule>(name, ExprParser(trim(parts[1])).parse(),
                                                   parts.size() == 3 ? trim(parts[2]) : name);
                rule->validate();
                res.rules.push_back(std::move(rule));
            } else {
                if (parts.size() != 2) throw std::runtime_error("Malformed record line (expected ID | key=value, ...)");
                Record rec{trim(parts[0]), {}};
                if (rec.id.empty()) throw std::runtime_error("Record has empty ID");
                for (const auto& item : split(parts[1], ',')) {
                    std::string kv = trim(item);
                    if (kv.empty()) continue;
                    size_t eq = kv.find('=');
                    if (eq == std::string::npos) throw std::runtime_error("Bad pair '" + kv + "' (missing '=')");
                    std::string key = trim(kv.substr(0, eq)), val = trim(kv.substr(eq + 1));
                    if (!ExprParser::is_valid_name(key)) throw std::runtime_error("Invalid variable name '" + key + "'");
                    char* end = nullptr;
                    double v = std::strtod(val.c_str(), &end);
                    if (val.empty() || *end != '\0') throw std::runtime_error("Non-numeric value '" + val + "' for '" + key + "'");
                    rec.ctx.set(key, v);
                }
                res.records.push_back(std::move(rec));
            }
        } catch (const std::exception& e) {
            res.warnings.push_back("Line " + std::to_string(line_no) + ": skipped - " + e.what());
        }
    }
    return res;
}
