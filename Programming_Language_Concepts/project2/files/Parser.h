#pragma once
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <vector>

#include "Expr.h"

// Bir kuralin tek bir kayit uzerindeki sonucu
struct RuleResult {
    enum Status { RULE_TRUE, RULE_FALSE, RULE_ERROR };
    Status status = RULE_FALSE;
    std::string error;
    bool has_computed = false;
    double computed = 0.0;
};

// Rule = isim + ifade agaci + aksiyon etiketi
class Rule {
private:
    std::string name_;
    ExprPtr expr_;
    std::string action_;

public:
    Rule(std::string name, ExprPtr expr, std::string action)
        : name_(std::move(name)), expr_(std::move(expr)), action_(std::move(action)) {}

    const std::string& name() const { return name_; }
    const std::string& action() const { return action_; }
    std::string expr_string() const { return expr_->to_string(); }

    // Yukleme sirasinda cagrilir: yapi + tip hatalari burada yakalanir
    void validate() const {
        if (!expr_) {
            throw std::runtime_error("Malformed rule: empty expression");
        }
        expr_->validate();
        if (expr_->result_type() != Value::BOOL) {
            std::string tname = Value::type_name(expr_->result_type());
            throw std::runtime_error("Rule expression must be boolean but is " + tname);
        }
    }

    // Calisma zamani hatalari disari sizmaz; sonuc RuleResult icinde doner
    RuleResult check(const Context& ctx) const {
        RuleResult res;
        try {
            bool ok = expr_->evaluate(ctx).as_bool();
            if (ok) {
                res.status = RuleResult::RULE_TRUE;
            } else {
                res.status = RuleResult::RULE_FALSE;
            }

            const Expr* part = expr_->computed_part();
            if (part != nullptr) {
                res.computed = part->evaluate(ctx).as_number();
                res.has_computed = true;
            }
        } catch (const DivisionByZeroError&) {
            res.status = RuleResult::RULE_ERROR;
            res.error = "Division by zero in expression " + expr_->to_string();
        } catch (const std::exception& e) {
            res.status = RuleResult::RULE_ERROR;
            res.error = e.what();
        }
        return res;
    }
};

// yardımcılar

inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

inline std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> out;
    std::istringstream is(s);
    std::string part;
    while (std::getline(is, part, sep)) {
        out.push_back(part);
    }
    if (!s.empty() && s.back() == sep) {
        out.push_back("");
    }
    return out;
}

inline bool is_valid_name(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    unsigned char first = static_cast<unsigned char>(s[0]);
    if (!std::isalpha(first) && s[0] != '_') {
        return false;
    }
    for (unsigned char c : s) {
        if (!std::isalnum(c) && c != '_') {
            return false;
        }
    }
    return true;
}

inline bool parse_number(const std::string& s, double& out) {
    if (s.empty()) {
        return false;
    }
    char* end = nullptr;
    out = std::strtod(s.c_str(), &end);
    return (*end == '\0');
}

// prefix parser
class ExprParser {
private:
    std::vector<std::string> tokens_;
    size_t pos_ = 0;

    static bool is_binary_op(const std::string& op) {
        return op == "AND" || op == "OR" ||
               op == "+"   || op == "-"  || op == "*"  || op == "/"  ||
               op == "=="  || op == "!=" || op == "<"  || op == "<=" ||
               op == ">"   || op == ">=";
    }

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
        return std::make_unique<CompareExpr>(CompareExpr::GE, std::move(l), std::move(r));
    }

    static ExprPtr parse_atom(const std::string& tok) {
        if (tok == "TRUE")  return std::make_unique<BoolLiteral>(true);
        if (tok == "FALSE") return std::make_unique<BoolLiteral>(false);

        unsigned char first = static_cast<unsigned char>(tok[0]);
        if (std::isdigit(first) || tok[0] == '-' || tok[0] == '+' || tok[0] == '.') {
            double num = 0.0;
            if (!parse_number(tok, num)) {
                throw std::runtime_error("Invalid number '" + tok + "'");
            }
            bool is_int = (tok.find_first_of(".eE") == std::string::npos);
            return std::make_unique<NumberLiteral>(num, is_int);
        }

        if (is_valid_name(tok)) {
            return std::make_unique<VariableExpr>(tok);
        }
        throw std::runtime_error("Unexpected token '" + tok + "'");
    }

    ExprPtr parse_expr() {
        if (pos_ >= tokens_.size()) {
            throw std::runtime_error("Unexpected end of expression");
        }

        std::string tok = tokens_[pos_++];

        if (tok == "(") {
            ExprPtr inner = parse_expr();
            if (pos_ >= tokens_.size() || tokens_[pos_] != ")") {
                throw std::runtime_error("Missing ')'");
            }
            pos_++;
            return inner;
        }
        if (tok == ")") {
            throw std::runtime_error("Unexpected ')'");
        }
        if (tok == "NOT") {
            return std::make_unique<NotExpr>(parse_expr());
        }
        if (is_binary_op(tok)) {
            ExprPtr left = parse_expr();   // once sol
            ExprPtr right = parse_expr();  // sonra sag
            return make_binary(tok, std::move(left), std::move(right));
        }
        return parse_atom(tok);
    }

public:
    explicit ExprParser(const std::string& text) {
        std::string spaced;
        for (char c : text) {
            if (c == '(' || c == ')') {
                spaced += ' ';
                spaced += c;
                spaced += ' ';
            } else {
                spaced += c;
            }
        }
        std::istringstream is(spaced);
        std::string tok;
        while (is >> tok) {
            tokens_.push_back(tok);
        }
    }

    ExprPtr parse() {
        ExprPtr e = parse_expr();
        if (pos_ < tokens_.size()) {
            throw std::runtime_error("Unexpected token '" + tokens_[pos_] + "' after end of expression");
        }
        return e;
    }
};

// dosya yukleyici 

struct Record {
    std::string id;
    Context ctx;
};

struct LoadResult {
    std::vector<std::unique_ptr<Rule>> rules; // polimorfik koleksiyon
    std::vector<Record> records;
    std::vector<std::string> warnings;
};

inline LoadResult load_file(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Cannot open input file '" + path + "'");
    }

    LoadResult result;
    enum Section { NONE, RULES, RECORDS };
    Section section = NONE;

    std::string raw;
    int line_no = 0;

    while (std::getline(in, raw)) {
        line_no++;
        std::string line = trim(raw);

        if (line.empty() || line[0] == '#') {
            continue;
        }
        if (line == "[RULES]") {
            section = RULES;
            continue;
        }
        if (line == "[RECORDS]") {
            section = RECORDS;
            continue;
        }

        try {
            if (section == NONE) {
                throw std::runtime_error("Line outside any section ([RULES]/[RECORDS])");
            }

            std::vector<std::string> parts = split(line, '|');

            if (section == RULES) {
                if (parts.size() < 2 || parts.size() > 3) {
                    throw std::runtime_error("Malformed rule line (expected NAME | EXPRESSION [| ACTION])");
                }
                std::string name = trim(parts[0]);
                if (!is_valid_name(name)) {
                    throw std::runtime_error("Invalid rule name '" + name + "'");
                }
                std::string action = name;
                if (parts.size() == 3) {
                    action = trim(parts[2]);
                }

                ExprPtr expr = ExprParser(trim(parts[1])).parse();
                std::unique_ptr<Rule> rule = std::make_unique<Rule>(name, std::move(expr), action);
                rule->validate();
                result.rules.push_back(std::move(rule));
            } else {
                if (parts.size() != 2) {
                    throw std::runtime_error("Malformed record line (expected ID | key=value, ...)");
                }

                Record rec;
                rec.id = trim(parts[0]);
                if (rec.id.empty()) {
                    throw std::runtime_error("Record has empty ID");
                }

                std::vector<std::string> pairs = split(parts[1], ',');
                for (const std::string& item : pairs) {
                    std::string kv = trim(item);
                    if (kv.empty()) {
                        continue;
                    }
                    size_t eq = kv.find('=');
                    if (eq == std::string::npos) {
                        throw std::runtime_error("Bad pair '" + kv + "' (missing '=')");
                    }
                    std::string key = trim(kv.substr(0, eq));
                    std::string val_text = trim(kv.substr(eq + 1));

                    if (!is_valid_name(key)) {
                        throw std::runtime_error("Invalid variable name '" + key + "'");
                    }
                    double val = 0.0;
                    if (!parse_number(val_text, val)) {
                        throw std::runtime_error("Non-numeric value '" + val_text + "' for '" + key + "'");
                    }
                    rec.ctx.set(key, val);
                }
                result.records.push_back(std::move(rec));
            }
        } catch (const std::exception& e) {
            result.warnings.push_back("Line " + std::to_string(line_no) + ": skipped - " + e.what());
        }
    }

    return result;
}
