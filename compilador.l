%option yylineno 

%{
// cabeçalho do arquivo
// bloco util para incluir bibliotecas padrão e definir variaveis globais 

#include "compilador.tab.h" // para utilizar os TOKENS criados pelo BISON

%}

/* Aqui podemos definir os macros para simplificar as expressões regulares*/
NUM     [0-9]+(.[0-9]+)?([Ee][+-]?{digitos})?
ID      [a-zA-Z_][a-zA-Z0-9_]*

%%

[ \t] {/*ignorar espacos em branco, incluindo tabs*/}
[ \n]       { } // incrementar o número da linha

"program"  { printf("TOKEN: PROGRAM\n"); return PROGRAM; }
"var"      { printf("TOKEN: VAR\n"); return VAR; }
"integer"  { printf("TOKEN: INTEIRO\n"); return INTEIRO; }
"real"     { printf("TOKEN: REAL\n"); return REAL; }
"function" { printf("TOKEN: FUNCTION\n"); return FUNCTION; }
"procedure" { printf("TOKEN: PROCEDURE\n"); return PROCEDURE; }
"begin"    { printf("TOKEN: BEGIN_TOKEN\n"); return BEGIN_TOKEN; }
"end"      { printf("TOKEN: END\n"); return END; }
"if"       { printf("TOKEN: IF\n"); return IF; }
"then"     { printf("TOKEN: THEN\n"); return THEN; }
"else"     { printf("TOKEN: ELSE\n"); return ELSE; }
"while"    { printf("TOKEN: WHILE\n"); return WHILE; }
"do"       { printf("TOKEN: DO\n"); return DO; }

"("        { printf("TOKEN: ABRE_PARENTESES\n"); return ABRE_PARENTESES; }
")"        { printf("TOKEN: FECHA_PARENTESES\n"); return FECHA_PARENTESES; }
"."        { printf("TOKEN: PONTO_FINAL\n"); return PONTO_FINAL; }
";"        { printf("TOKEN: PONTO_VIRGULA\n"); return PONTO_VIRGULA; }
","        { printf("TOKEN: VIRGULA\n"); return VIRGULA; }

{NUM}     { printf("TOKEN: NUM (%s)\n", yytext); yylval = atoi(yytext); return NUM; }
{ID}      { printf("TOKEN: ID (%s)\n", yytext); yytext = strdup(yytext); return ID; }

":="      { printf("TOKEN: OPERADOR_ATRIBUICAO\n"); return OPERADOR_ATRIBUICAO; }
":"        { printf("TOKEN: DOIS_PONTOS\n"); return DOIS_PONTOS; }
"+"       { printf("TOKEN: MAIS\n"); return MAIS; }
"-"       { printf("TOKEN: MENOS\n"); return MENOS; }
"*"       { printf("TOKEN: OPERADOR_MULTIPLICATIVO\n"); return OPERADOR_MULTIPLICATIVO; }
"div"       { printf("TOKEN: OPERADOR_MULTIPLICATIVO\n"); return OPERADOR_MULTIPLICATIVO; }
"mod"       { printf("TOKEN: OPERADOR_MULTIPLICATIVO\n"); return OPERADOR_MULTIPLICATIVO; }
"and"       { printf("TOKEN: OPERADOR_MULTIPLICATIVO\n"); return OPERADOR_MULTIPLICATIVO; }
"/"       { printf("TOKEN: OPERADOR_MULTIPLICATIVO\n"); return OPERADOR_MULTIPLICATIVO; }
"="       { printf("TOKEN: OPERADOR_RELACIONAL\n"); return OPERADOR_RELACIONAL; }
"<>"      { printf("TOKEN: OPERADOR_RELACIONAL\n"); return OPERADOR_RELACIONAL; }
"<"       { printf("TOKEN: OPERADOR_RELACIONAL\n"); return OPERADOR_RELACIONAL; }
"<="      { printf("TOKEN: OPERADOR_RELACIONAL\n"); return OPERADOR_RELACIONAL; }
">"       { printf("TOKEN: OPERADOR_RELACIONAL\n"); return OPERADOR_RELACIONAL; }
">="      { printf("TOKEN: OPERADOR_RELACIONAL\n"); return OPERADOR_RELACIONAL; }
"or"      { printf("TOKEN: OR\n"); return OR; }


%%

// Sem codigo aqui, flex sera usado pelo bison e nao 'standalone'