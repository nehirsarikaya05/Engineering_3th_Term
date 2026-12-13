#pragma once
#include <stdexcept>
#include <string>

// Bolme hatasi ozel tip: Rule bunu yakalayip hata mesajina ifadeyi ekler.
class DivisionByZeroError : public std::runtime_error {
public:
    DivisionByZeroError() : std::runtime_error("Division by zero") {}
};

// Tagged value: ya NUMBER ya BOOL tasir; yanlis tipte erisim "type mismatch" firlatir.
class Value {
public:
    enum Type { NUMBER, BOOL };

private:
    Type type_;
    double num_;
    bool b_;
    Value(Type t, double n, bool b) : type_(t), num_(n), b_(b) {}   // private ctor

public:
    static Value number(double n) { return Value(NUMBER, n, false); }
    static Value boolean(bool b)  { return Value(BOOL, 0.0, b); }

    static const char* type_name(Type t) { return t == NUMBER ? "number" : "boolean"; }

    Type type() const { return type_; }
    bool is_number() const { return type_ == NUMBER; }
    bool is_bool()   const { return type_ == BOOL; }

    double as_number() const {
        if (type_ != NUMBER) throw std::runtime_error("Type mismatch: expected number");
        return num_;
    }
    bool as_bool() const {
        if (type_ != BOOL) throw std::runtime_error("Type mismatch: expected boolean");
        return b_;
    }
};
