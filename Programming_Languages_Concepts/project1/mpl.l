%{
#include <stdio.h>
%}

%option noyywrap yylineno

SAYI      [0-9]
HARF      [a-zA-Z]
ONALTILIK [0-9a-fA-F]

%%

[ \t\r\n]+            ;
"#".*                 ;

 /* modul */
"modul"              { return MODUL; }
"basla"              { return BASLA; }
"bitir"              { return BITIR; }

 /* in out */	
"giris"              { return GIRIS; }
"cikis"              { return CIKIS; }
"hep"                { return HEP; }

 /* kosullar */
"eger"               { return EGER; }
"yoksa"              { return YOKSA; }

 /* kapılar */
"veya"               { return VEYA; }
"ve"                 { return VE; }
"degil"              { return DEGIL; }
"ya_ya"              { return YAYA; }

 /* tipler */
"bit"                 { return BIT; }
"tam"                 { return TAM; }
"ondalik"             { return ONDA; }
"harf"                { return HARF; }


"while"               { return WHILE; }
"do"                  { return DO; }
"endwhile"            { return ENDWHILE; }

 /* Sabitler */
[0-9]+\.[0-9]+        { return FLOAT_CONST; }
[0-9]+                { return INT_CONST; }
'[^'\n]'              { return CHAR_CONST; }

 /* Identifier */
[a-zA-Z][a-zA-Z0-9_]* { return IDENTIFIER; }

 /* Operatörler (çok karakterliler tek karakterlilerle çakışsa da en uzun eşleşme kazanır) */
":="                  { return ASSIGN; }
"=="                  { return EQ; }
"!="                  { return NE; }
"<="                  { return LE; }
">="                  { return GE; }
"<"                   { return LT; }
">"                   { return GT; }
"+"                   { return PLUS; }
"-"                   { return MINUS; }
"*"                   { return MUL; }
"/"                   { return DIV; }

 /* punctuation */
";"                   { return SEMI; }
","                   { return COMMA; }
":"                   { return COLON; }
"("                   { return LPAREN; }
")"                   { return RPAREN; }

 /* invalid character */
.                     { printf("Lexical error at line %d: unexpected '%s'\n", yylineno, yytext);
                        return INVALID; }

%%
