%{
#include <stdio.h>
%}

%option noyywrap yylineno

%%

[ \t\r\n]+            ;
"#".*                 ;

 /* module */
"modul"              { return MODUL; }
"tel"                { return TEL; }
"yazmac"             { return YAZMAC; }

 /* in out */	
"giris"              { return GIRIS; }
"cikis"              { return CIKIS; }

 /* loops */
"hep"                { return HEP; }
"tekrar"             { return TEKRAR; }

 /* conditions */
"eger"               { return EGER; }
"yoksa"              { return YOKSA; }

 /* gates */
"veya"               { return VEYA; }
"ve"                 { return VE; }
"degil"              { return DEGIL; }
"ya_ya"              { return XOR; }

 /* clock edges */
"yukselen"           { return YUKSELEN; }
"alcalan"            { return ALCALAN; }
 
 /* types */
"bit"                 { return BIT; }
"tam"                 { return TAM; }
"ondalik"             { return ONDA; }
"harf"                { return HARF; }

 /* consts */
[0-9]+\.[0-9]+        { return FLOAT_CONST; }
[0-9]+                { return INT_CONST; }
'[^'\n]'              { return CHAR_CONST; }
0[xX][0-9a-fA-F]+     { return ONALTILIK; }
0[bB][01]+            { return BIN_CONST; }

 /* identifiers */
[a-zA-Z][a-zA-Z0-9_]* { return IDENTIFIER; }

 /* operators */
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
"{"                   { return LCURL; }
"}"                   { return RCURL; }
"["                   { return LSQUARE; }
"]"                   { return RSQUARE; }

 /* invalid character */
.   { fprintf(stderr, "Lexical error at line %d: unexpected '%s'\n", yylineno, yytext);
      return INVALID; }

%%
