#pragma once
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <vector>

#include "Context.h"
#include "Expr.h"
#include "Rule.h"

// ---------------------------------------------------------------------------
// Prefix ifade parseri:  OP expr expr | NOT expr | ( expr ) | sayi | TRUE/FALSE | degisken
// ---------------------------------------------------------------------------
class ExprParser {
    std::vector<std::string> t_;
    size_t p_ = 0;

    static bool is_binary_op(const std::string& s) {
        static const char* ops[] = {"AND","OR","+","-","*","/","==","!=","<","<=",">",">="};
        for (auto o : ops) if (s == o) return true;
        return false;
    }

    static ExprPtr make_binary(const std::string& op, ExprPtr l, ExprPtr r) {
        if (op == "AND") return std::make_unique<AndExpr>(std::move(l), std::move(r));
        if (op == "OR")  return std::make_unique<OrExpr>(std::move(l), std::move(r));
        if (op == "+")   return std::make_unique<AddExpr>(std::move(l), std::move(r));
        if (op == "-")   return std::make_unique<SubExpr>(std::move(l), std::move(r));
        if (op == "*")   return std::make_unique<MulExpr>(std::move(l), std::move(r));
        if (op == "/")   return std::make_unique<DivExpr>(std::move(l), std::move(r));
        CompareExpr::Op c = op == "==" ? CompareExpr::EQ : op == "!=" ? CompareExpr::NE :
                            op == "<"  ? CompareExpr::LT : op == "<=" ? CompareExpr::LE :
                            op == ">"  ? CompareExpr::GT : CompareExpr::GE;
        return std::make_unique<CompareExpr>(c, std::move(l), std::move(r));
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
        if (std::isalpha(c) || c == '_') {
            for (unsigned char ch : tok)
                if (!std::isalnum(ch) && ch != '_') throw std::runtime_error("Invalid identifier '" + tok + "'");
            return std::make_unique<VariableExpr>(tok);
        }
        throw std::runtime_error("Unexpected token '" + tok + "'");
    }

    ExprPtr parse_expr() {
        if (p_ >= t_.size()) throw std::runtime_error("Unexpected end of expression");
        std::string tok = t_[p_++];
        if (tok == "(") {
            ExprPtr e = parse_expr();
            if (p_ >= t_.size() || t_[p_] != ")") throw std::runtime_error("Missing ')'");
            ++p_;
            return e;
        }
        if (tok == ")") throw std::runtime_error("Unexpected ')'");
        if (tok == "NOT") return std::make_unique<NotExpr>(parse_expr());
        if (is_binary_op(tok)) {
            ExprPtr l = parse_expr();      // sira onemli: ayri satirlarda
            ExprPtr r = parse_expr();
            return make_binary(tok, std::move(l), std::move(r));
        }
        return parse_atom(tok);
    }

public:
    explicit ExprParser(const std::string& text) {
        std::string spaced;
        for (char c : text) {
            if (c == '(' || c == ')') { spaced += ' '; spaced += c; spaced += ' '; }
            else spaced += c;
        }
        std::istringstream is(spaced);
        std::string tok;
        while (is >> tok) t_.push_back(tok);
    }

    ExprPtr parse() {
        ExprPtr e = parse_expr();
        if (p_ < t_.size()) throw std::runtime_error("Unexpected token '" + t_[p_] + "' after end of expression");
        return e;
    }
};

// ---------------------------------------------------------------------------
// Dosya yukleyici
// ---------------------------------------------------------------------------
struct Record {
    std::string id;
    Context ctx;
};

struct LoadResult {
    std::vector<std::unique_ptr<Rule>> rules;     // polimorfik koleksiyon
    std::vector<Record> records;
    std::vector<std::string> warnings;
};

inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

inline std::vector<std::string> split(const std::string& s, char d) {
    std::vector<std::string> out;
    std::string cur;
    std::istringstream is(s);
    while (std::getline(is, cur, d)) out.push_back(cur);
    if (!s.empty() && s.back() == d) out.push_back("");
    return out;
}

inline bool valid_name(const std::string& s) {
    if (s.empty() || !(std::isalpha((unsigned char)s[0]) || s[0] == '_')) return false;
    for (unsigned char c : s) if (!std::isalnum(c) && c != '_') return false;
    return true;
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

        auto warn = [&](const std::string& m) {
            res.warnings.push_back("Line " + std::to_string(line_no) + ": " + m);
        };

        try {
            if (section == NONE) throw std::runtime_error("Line outside any section ([RULES]/[RECORDS])");

            std::vector<std::string> parts = split(line, '|');
            if (section == RULES) {
                if (parts.size() < 2 || parts.size() > 3)
                    throw std::runtime_error("Malformed rule line (expected NAME | EXPRESSION [| ACTION])");
                std::string name = trim(parts[0]);
                if (!valid_name(name)) throw std::runtime_error("Invalid rule name '" + name + "'");
                ExprPtr e = ExprParser(trim(parts[1])).parse();
                std::string action = parts.size() == 3 ? trim(parts[2]) : name;
                auto rule = std::make_unique<Rule>(name, std::move(e), action);
                rule->validate();
                res.rules.push_back(std::move(rule));
            } else {
                if (parts.size() != 2) throw std::runtime_error("Malformed record line (expected ID | key=value, ...)");
                Record rec;
                rec.id = trim(parts[0]);
                if (rec.id.empty()) throw std::runtime_error("Record has empty ID");
                for (const std::string& item : split(parts[1], ',')) {
                    std::string kv = trim(item);
                    if (kv.empty()) continue;
                    size_t eq = kv.find('=');
                    if (eq == std::string::npos) throw std::runtime_error("Bad pair '" + kv + "' (missing '=')");
                    std::string key = trim(kv.substr(0, eq)), val = trim(kv.substr(eq + 1));
                    if (!valid_name(key)) throw std::runtime_error("Invalid variable name '" + key + "'");
                    char* end = nullptr;
                    double v = std::strtod(val.c_str(), &end);
                    if (val.empty() || *end != '\0') throw std::runtime_error("Non-numeric value '" + val + "' for '" + key + "'");
                    rec.ctx.set(key, v);
                }
                res.records.push_back(std::move(rec));
            }
        } catch (const std::exception& e) {
            warn(std::string("skipped - ") + e.what());
        }
    }
    return res;
}
