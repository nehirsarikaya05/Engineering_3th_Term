#pragma once
#include <map>
#include <stdexcept>
#include <string>

class Context {
    private:                                   // dokunulmaz private
        std::map<std::string, double> vars_;   // vars_["ali"] = 7.2; 

    public:
        void set(const std::string& name, double value) {
            vars_[name] = value;  //// a.set("ali", 7.2); 
        }

        bool has(const std::string& name) const {
            return vars_.find(name) != vars_.end(); 
        }
        
        double get(const std::string& name) const {   //// find ve endi kıyaslayacak, eğer fonksiyona verilen parametre elimizde yoksa
            auto it = vars_.find(name);               //// try except formatında hata fırlatacak
            if (it == vars_.end()) {
                throw std::runtime_error("Undefined variable '" + name + "'");   //// try catch bloğunda bu hata throw olacak
            }
            return it->second;   //////  eğer varsa vars'ın double'ını döndürecek
        }
        bool empty() const { return vars_.empty(); }
};



