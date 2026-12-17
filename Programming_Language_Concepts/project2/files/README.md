# COM2043 Project 2 - OOP Expression & Rule Evaluation System (C++17)

## Derleme / Calistirma
    g++ -std=c++17 -Wall -Wextra -o rule_engine main.cpp
    ./rule_engine input.txt
    ./rule_engine tests/test_nested.txt
    ./rule_engine tests/test_errors.txt

## Dosyalar
| Dosya | Icerik |
|---|---|
| Context.h | Kayit basina degisken baglamlari (set/get/has, tanimsiz degisken -> hata) |
| Value.h   | NUMBER/BOOL tasiyan tagged value, DivisionByZeroError |
| Expr.h    | Abstract `Expr` + 14 somut sinif (Composite hiyerarsisi) |
| Rule.h    | Rule (isim + Expr agaci + aksiyon etiketi), hatalari yakalayan `check()` |
| Parser.h  | Prefix ifade parseri + [RULES]/[RECORDS] dosya yukleyici (bozuk satirlari atlar) |
| main.cpp  | Kurallari yukler, tum kayitlar icin tum kurallari degerlendirir, ozet basar |

## Tasarim ozeti
- **Composite**: `Expr` -> `NumberLiteral, BoolLiteral, VariableExpr` (leaf); `BinaryExpr` -> `ArithmeticExpr` (`Add/Sub/Mul/Div`), `CompareExpr`, `AndExpr`, `OrExpr`; `NotExpr` (unary).
- **Dynamic dispatch**: `evaluate/to_string/validate` sanal; hicbir yerde tip-etiketi `if/switch` yok.
- **Template Method**: `ArithmeticExpr::evaluate` ortak, `apply()` alt siniflarda.
- **Short-circuit**: `AndExpr`/`OrExpr` sag cocugu gerekmedikce degerlendirmez.
- **Statik tip kontrolu**: `validate()` yukleme aninda `AND 5 ...`, `+ TRUE 5` gibi hatalari yakalar; hatali kural yuklenmez, uyari basilir.
- **Calisma zamani hatalari**: tanimsiz degisken, sifira bolme `Rule::check()` icinde yakalanir; program cokmez.
- **Opsiyonel aksiyon etiketi**: `NAME | EXPR | ACTION` (verilmezse aksiyon = kural adi).
