#pragma once
#include <map>
#include <stdexcept>
#include <string>

// Tek bir kayit (ogrenci/islem) icin degisken baglamalari: isim -> deger.
class Context {
private:                                   // disaridan dogrudan erisim yok (encapsulation)
    std::map<std::string, double> vars_;

public:
    void set(const std::string& name, double value) { vars_[name] = value; }

    bool has(const std::string& name) const { return vars_.find(name) != vars_.end(); }

    double get(const std::string& name) const {
        auto it = vars_.find(name);
        if (it == vars_.end())
            throw std::runtime_error("Undefined variable '" + name + "'");
        return it->second;
    }
};
