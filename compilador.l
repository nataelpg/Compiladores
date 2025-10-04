%option yylineno 

%{
// cabeçalho do arquivo
// bloco util para incluir bibliotecas padrão e definir variaveis globais 

#include "compilador.tab.h" // para utilizar os TOKENS criados pelo BISON

%}

/* Aqui podemos definir os macros para simplificar as expressões regulares*/
NUM     [0-9]+
ID      [a-zA-Z_][a-zA-Z0-9_]*

%%

[ \t] {/*ignorar espacos em branco, incluindo tabs*/}

"program"  { return PROGRAM; }
"var"      { return VAR; }
"integer"    { return INTEIRO; }
"real"       { return REAL; }
"function" { return FUNCTION; }
"procedure" { return PROCEDURE; }
"begin"    { return BEGIN_TOKEN; }
"end"      { return END; }
"if"       { return IF; }
"then"     { return THEN; }
"else"     { return ELSE; }
"while"    { return WHILE; }
"do"       { return DO; }
"("       { return ABRE_PARENTESES; }
")"       { return FECHA_PARENTESES; }
"."       { return PONTO_FINAL; }
";"       { return PONTO_VIRGULA; }
","       { return VIRGULA; }
":"       { return DOIS_PONTOS; }

{NUM} {yylval.valor = atoi(yytext); return NUM; }
{ID}  { yylval.nome = strdup(yytext); return ID; }

":="      { return ATRIBUICAO; }
"+"       { return MAIS; }
"-"       { return MENOS; }
"*"       { return OPERADOR_MULTIPLICATIVO; }
"="       { return OPERADOR_RELACIONAL; }
"or"      { return OR; }


%%

// Sem codigo aqui, flex sera usado pelo bison e nao 'standalone'