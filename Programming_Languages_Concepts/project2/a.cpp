#include <iostream> // <stdio.h>
#include <string>   // char* & <string.h> 
#include <map>    // python dict 
#include <stdexcept> // try except

class Context {
private:                                   // dokunulmaz private
    std::map<std::string, double> vars_;   // vars_["ali"] = 7.2; 

public:
    void set(const std::string& name, double value) {
        vars_[name] = value;  // a.set("ali", 7.2); 
    }

    bool has(const std::string& name) const {
        return vars_.find(name) != vars_.end(); 
    }
    
    double get(const std::string& name) const {   //// find ve endi kıyaslayacak, eğer fonksiyona verilen parametre elimizde yoksa
      auto it = vars_.find(name);                 /// try except formatında hata fırlatacak
      if (it == vars_.end()) {
          throw std::runtime_error("Undefined variable '" + name + "'");
      }
      return it->second;   //////  eğer varsa vars'ın double'ını döndürecek
    }
};

class Value {
public:
    enum Type { NUMBER, BOOL };     // C'deki enum iki seçenek

private:
    Type type_;
    double num_;
    bool b_;
    
    // constructor private 
    Value(Type t, double n, bool b) : type_(t), num_(n), b_(b) {}

public:
   
    static Value number(double n) { return Value(NUMBER, n, false); }  /// örnek 2.7 geldi NUMBER tipini verdik rastgele bool verdik 
    static Value boolean(bool b)  { return Value(BOOL, 0.0, b); }  ///// BOOL tipini enumdan, Double'ı boş koyduk ve boolean değeri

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

int main(void){
    Context first;
    first.set("ali", 7.20);
    std::cout << first.has("ali") << "\n";
    
    std::cout << first.get("ali") << "\n";
    
    try {
        std::cout << first.get("yok") << "\n";    ///// bunu get etmeyi denicez ama öyle bi şey yok /// throw metotumuzdan fırlayacak
    } catch (const std::runtime_error& e) {
        std::cout << "Error: " << e.what() << "\n";  ////// ÖNCE CATCH basıldı ... ve throw mesajı ....
    }

    Value a = Value::number(2.7);
    Value b = Value::boolean(true);

    std::cout << a.as_number() << "\n";      // 2.7
    std::cout << b.as_bool() << "\n";        // 1

    try {
        b.as_number();                       // booldan sayı istiyoruz hata fırlatacak
    } catch (const std::runtime_error& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
