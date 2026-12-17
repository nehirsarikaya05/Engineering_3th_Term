#pragma once
#include <stdexcept>
#include <string>

////
class DivisionByZeroError : public std::runtime_error { /// runtime_error sınıfından miras aldık 
public:
    DivisionByZeroError() : std::runtime_error("Division by zero") {}  //// polymorphik kimlik kazandırdık
};                                                                       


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

    bool is_number() const { return type_ == NUMBER; } ///// enum'a bakıp type döndürecek
    bool is_bool()   const { return type_ == BOOL; } 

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

