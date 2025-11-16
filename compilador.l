%option yylineno 

%{

#include "tabela_simbolos.h"
#include "compilador.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int VERBOSE = 0;

#define PRINT_VERBOSE(...) \
    do { if (VERBOSE) printf(__VA_ARGS__); } while (0)

%}

digitos [0-9]+
NUM     [0-9]+(.[0-9]+)?([Ee][+-]?{digitos})?
ID      [a-zA-Z_][a-zA-Z0-9_]*
REAL    {digitos}\.{digitos}([Ee][+-]?{digitos})?

%%

[ \t]           { }
[ \n]           { } 

"program"       { PRINT_VERBOSE("TOKEN: PROGRAM\n"); return PROGRAM; }
"var"           { PRINT_VERBOSE("TOKEN: VAR\n"); return VAR; }
"integer"       { PRINT_VERBOSE("TOKEN: INTEIRO\n"); return INTEIRO; }
"real"          { PRINT_VERBOSE("TOKEN: REAL\n"); return REAL; }
"function"      { PRINT_VERBOSE("TOKEN: FUNCTION\n"); return FUNCTION; }
"procedure"     { PRINT_VERBOSE("TOKEN: PROCEDURE\n"); return PROCEDURE; }
"begin"         { PRINT_VERBOSE("TOKEN: BEGIN_TOKEN\n"); return BEGIN_TOKEN; }
"end"           { PRINT_VERBOSE("TOKEN: END\n"); return END; }
"if"            { PRINT_VERBOSE("TOKEN: IF\n"); return IF; }
"then"          { PRINT_VERBOSE("TOKEN: THEN\n"); return THEN; }
"else"          { PRINT_VERBOSE("TOKEN: ELSE\n"); return ELSE; }
"while"         { PRINT_VERBOSE("TOKEN: WHILE\n"); yylval.bloco = malloc(sizeof(bloco_t)); return WHILE; }
"do"            { PRINT_VERBOSE("TOKEN: DO\n"); return DO; }
"("             { PRINT_VERBOSE("TOKEN: ABRE_PARENTESES\n"); return ABRE_PARENTESES; }
")"             { PRINT_VERBOSE("TOKEN: FECHA_PARENTESES\n"); return FECHA_PARENTESES; }
"."             { PRINT_VERBOSE("TOKEN: PONTO_FINAL\n"); return PONTO_FINAL; }
";"             { PRINT_VERBOSE("TOKEN: PONTO_VIRGULA\n"); return PONTO_VIRGULA; }
","             { PRINT_VERBOSE("TOKEN: VIRGULA\n"); return VIRGULA; }
":="            { PRINT_VERBOSE("TOKEN: OPERADOR_ATRIBUICAO\n"); return OPERADOR_ATRIBUICAO; }
":"             { PRINT_VERBOSE("TOKEN: DOIS_PONTOS\n"); return DOIS_PONTOS; }
"+"             { PRINT_VERBOSE("TOKEN: MAIS\n"); yylval.str = strdup(yytext); return MAIS; }
"-"             { PRINT_VERBOSE("TOKEN: MENOS\n"); yylval.str = strdup(yytext); return MENOS; }
"*"             { PRINT_VERBOSE("TOKEN: OPERADOR_MULTIPLICATIVO\n"); yylval.tipo_operacao = OP_MULTIPLICACAO; return OPERADOR_MULTIPLICATIVO; }
"div"           { PRINT_VERBOSE("TOKEN: OPERADOR_MULTIPLICATIVO\n"); yylval.tipo_operacao = OP_DIV; return OPERADOR_MULTIPLICATIVO; }
"mod"           { PRINT_VERBOSE("TOKEN: OPERADOR_MULTIPLICATIVO\n"); yylval.tipo_operacao = OP_MOD; return OPERADOR_MULTIPLICATIVO; }
"and"           { PRINT_VERBOSE("TOKEN: OPERADOR_MULTIPLICATIVO\n"); yylval.tipo_operacao = OP_AND; return OPERADOR_MULTIPLICATIVO; }
"/"             { PRINT_VERBOSE("TOKEN: OPERADOR_MULTIPLICATIVO\n"); yylval.tipo_operacao = OP_DIVISAO; return OPERADOR_MULTIPLICATIVO; }
"="             { PRINT_VERBOSE("TOKEN: OPERADOR_RELACIONAL\n"); yylval.tipo_operacao = OP_IGUAL; return OPERADOR_RELACIONAL; }
"<>"            { PRINT_VERBOSE("TOKEN: OPERADOR_RELACIONAL\n"); yylval.tipo_operacao = OP_DIFERENTE; return OPERADOR_RELACIONAL; }
"<"             { PRINT_VERBOSE("TOKEN: OPERADOR_RELACIONAL\n"); yylval.tipo_operacao = OP_MENOR; return OPERADOR_RELACIONAL; }
"<="            { PRINT_VERBOSE("TOKEN: OPERADOR_RELACIONAL\n"); yylval.tipo_operacao = OP_MENOR_IGUAL; return OPERADOR_RELACIONAL; }
">"             { PRINT_VERBOSE("TOKEN: OPERADOR_RELACIONAL\n"); yylval.tipo_operacao = OP_MAIOR; return OPERADOR_RELACIONAL; }
">="            { PRINT_VERBOSE("TOKEN: OPERADOR_RELACIONAL\n"); yylval.tipo_operacao = OP_MAIOR_IGUAL; return OPERADOR_RELACIONAL; }
"or"            { PRINT_VERBOSE("TOKEN: OR\n"); return OR; }

{NUM}           { PRINT_VERBOSE("TOKEN: NUM (%s)\n", yytext); yylval.str = strdup(yytext); return NUM; }
{REAL}          { PRINT_VERBOSE("TOKEN: REAL (%s)\n", yytext); yylval.str = strdup(yytext); return NUM; }
{ID}            { PRINT_VERBOSE("TOKEN: ID (%s)\n", yytext); yylval.str = strdup(yytext); return ID; }


%%

// Sem codigo aqui, flex sera usado pelo bison e nao 'standalone'