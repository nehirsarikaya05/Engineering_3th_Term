%{
#include <stdio.h>
#include <stdlib.h>
int yylex(void);
void yyerror(const char *s);
extern int yylineno;
int error_count = 0;
%}

%token MODUL TEL YAZMAC GIRIS CIKIS HEP TEKRAR EGER YOKSA
%token VEYA VE DEGIL XOR YUKSELEN ALCALAN
%token BIT TAM ONDA HARF
%token FLOAT_CONST INT_CONST CHAR_CONST ONALTILIK BIN_CONST IDENTIFIER
%token ASSIGN EQ NE LE GE LT GT PLUS MINUS MUL DIV
%token SEMI COMMA COLON LPAREN RPAREN LCURL RCURL LSQUARE RSQUARE
%token INVALID


%left  VEYA
%left  XOR
%left  VE
%right DEGIL
%nonassoc EQ NE LT GT LE GE
%left  PLUS MINUS
%left  MUL DIV
%right UMINUS

%%

program     : module_decl | module_decl program ;
module_decl : MODUL identifier LPAREN port_list RPAREN LCURL statement_list RCURL ;

port_list   : port | port COMMA port_list ;
port        : direction storage BIT  identifier
            | direction storage BIT  identifier width
            | direction storage TAM  identifier
            | direction storage ONDA identifier
            | direction storage HARF identifier ;

storage     : /* bos */ | TEL | YAZMAC ;
direction   : GIRIS | CIKIS ;
edge        : YUKSELEN | ALCALAN ;

var_decl    : storage BIT  identifier_list ASSIGN BIN_CONST
            | storage TAM  identifier_list ASSIGN number
            | storage ONDA identifier_list ASSIGN FLOAT_CONST
            | storage HARF identifier_list ASSIGN CHAR_CONST
            | storage BIT  identifier width ASSIGN BIN_CONST ;

number      : INT_CONST | ONALTILIK ;
width       : LSQUARE INT_CONST COLON INT_CONST RSQUARE ;

identifier      : IDENTIFIER ;
identifier_list : identifier | identifier COMMA identifier_list ;

always      : HEP LPAREN MUL RPAREN LCURL statement_list RCURL
            | HEP LPAREN edge identifier RPAREN LCURL statement_list RCURL ;

expr        : expr PLUS expr | expr MINUS expr | expr MUL expr | expr DIV expr
            | expr EQ expr | expr NE expr | expr LT expr | expr GT expr
            | expr LE expr | expr GE expr
            | expr VE expr | expr VEYA expr | expr XOR expr
            | DEGIL expr
            | MINUS expr %prec UMINUS      
            | LPAREN expr RPAREN
            | number | FLOAT_CONST | identifier | BIN_CONST | CHAR_CONST ;

assign      : identifier ASSIGN expr ;

statement_list : statement | statement statement_list ;
statement   : var_decl SEMI | assign SEMI | if_else | loop | always ;

if_else     : EGER LPAREN condition RPAREN LCURL statement_list RCURL
            | EGER LPAREN condition RPAREN LCURL statement_list RCURL
              YOKSA LCURL statement_list RCURL ;

condition   : expr ;
loop        : TEKRAR LPAREN condition RPAREN LCURL statement_list RCURL ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, s);
    error_count++;
}

int main(void) {
    if (yyparse() == 0 && error_count == 0) printf("OK\n");
    return error_count ? 1 : 0;
}
statement   : var_decl | if_else | loop | always | assign ;

if_else     : EGER LPAREN condition RPAREN LCURL statement_list RCURL
            | EGER LPAREN condition RPAREN LCURL statement_list RCURL
              YOKSA LCURL statement_list RCURL ;

condition   : expr ;
loop        : TEKRAR LPAREN condition RPAREN LCURL statement_list RCURL ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, s);
    error_count++;
}

int main(void) {
    if (yyparse() == 0 && error_count == 0) printf("OK\n");
    return error_count ? 1 : 0;
}
#include "lex.yy.c"
