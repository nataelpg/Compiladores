%{
#include <stdio.h>
#include <stdlib.h>
#include "tabela_simbolos.h"
#include "tradutor.h"

int yylex();
extern FILE *yyin;
extern int yylineno;
void yyerror(const char *s);
simbolo_t *tabela[TABLE_SIZE];
int escopo_atual = 0;
FILE *output;
int t_counter = 0;
int b_counter = 0;

%}

// Faz com que os erros sintaticos sejam bem detalhados
%define parse.error detailed

%union {
    int int_val;
    double real_val;
    char* str;
    TipoValor tipo_valor;
    lista_simbolos_t* lista_simbolos;
    lista_args_t *lista_argumentos;
    termo_t *termo;
    simbolo_t *simbolo;
    TipoOperacao tipo_operacao;
    bloco_t *bloco;
    lista_termos_t *lista_termos;
}

// Lista de TOKENS da gramatica. No caso, apenas simbolos terminais
%token PROGRAM VAR 
%token INTEIRO REAL
%token FUNCTION PROCEDURE BEGIN_TOKEN END 
%token IF THEN ELSE DO 
%token OPERADOR_ATRIBUICAO OR
%token ABRE_PARENTESES FECHA_PARENTESES
%token PONTO_FINAL PONTO_VIRGULA VIRGULA DOIS_PONTOS

%token <str> ID
%token <num_val> INT_VAL
%token <real_val> REAL_VAL
%token <str> NUM
%token <tipo_operacao> OPERADOR_MULTIPLICATIVO
%token <str> MAIS
%token <str> MENOS
%token <tipo_operacao> OPERADOR_RELACIONAL
%token <bloco> WHILE

%type <tipo_valor> TIPO
%type <lista_simbolos> LISTA_DE_IDENTIFICADORES
%type <lista_argumentos> LISTA_DE_PARAMETROS
%type <lista_argumentos> ARGUMENTOS
%type <termo> TERMO
%type <termo> FATOR
%type <termo> EXPRESSAO_SIMPLES
%type <termo> EXPRESSAO
%type <simbolo> VARIAVEL
%type <simbolo> CABECALHO_DE_SUBPROGRAMA
%type <str> SINAL
%type <lista_termos> LISTA_DE_EXPRESSOES

// Define a associatividade dessas operacoes. A precedencia ja esta incluida na gramatica
%left MAIS MENOS OR

%%

PROGRAMA: PROGRAM {addCabecalho(output);} ID ABRE_PARENTESES LISTA_DE_IDENTIFICADORES FECHA_PARENTESES PONTO_VIRGULA { imprimir_tabela(tabela); }
        DECLARACOES
        DECLARACOES_DE_SUBPROGRAMAS { addMain(output); }
        ENUNCIADO_COMPOSTO 
        PONTO_FINAL { addEnd(output); }
        ;

LISTA_DE_IDENTIFICADORES: ID 
                            { 
                                simbolo_t *simbolo = buscar_simbolo($1, tabela, escopo_atual);
                                if(simbolo) {
                                    fprintf(stderr, "\033[1;35mWarning:\033[0m Váriavel %s ja declarada (linha %d)\n", $1, yylineno);
                                }
                                $$ = insere_lista_simbolos(NULL, novo_simbolo($1, T_VARIAVEL, escopo_atual)); 
                            }
                        | LISTA_DE_IDENTIFICADORES VIRGULA ID 
                        {
                            
                            $$ = insere_lista_simbolos($1, novo_simbolo($3, T_VARIAVEL, escopo_atual));
                        }
                        ;

DECLARACOES: DECLARACOES VAR LISTA_DE_IDENTIFICADORES DOIS_PONTOS TIPO PONTO_VIRGULA 
            {
                atualiza_tipo_simbolos($3, $5, V_GLOBAL);
                insere_simbolos_ts(tabela, $3);
                addVar(output, $3, escopo_atual);
                free_lista_simbolo($3);
            }
    | /* empty */
    ;

TIPO: INTEIRO   {$$ = T_INTEIRO;}
    | REAL      {$$ = T_REAL;}
    ;

DECLARACOES_DE_SUBPROGRAMAS: DECLARACOES_DE_SUBPROGRAMAS DECLARACAO_DE_SUBPROGRAMA PONTO_VIRGULA
                           |
                           ;

DECLARACAO_DE_SUBPROGRAMA: CABECALHO_DE_SUBPROGRAMA DECLARACOES ENUNCIADO_COMPOSTO 
                        { 
                            fimFuncao(output, $1, escopo_atual);
                            remove_simbolos_escopo(tabela, escopo_atual);
                            escopo_atual--; 
                            if(PRINT) printf("Retornando ao escopo %d\n", escopo_atual);
                        }
                        ;

CABECALHO_DE_SUBPROGRAMA:
    FUNCTION ID 
        {
            simbolo_t *simbolo1 = novo_simbolo($2, T_FUNCAO, escopo_atual);
            inserir_simbolo(simbolo1, tabela);
            escopo_atual++;
            if(PRINT) printf("Novo escopo para função %s: %d\n", $2, escopo_atual);
            imprimir_tabela(tabela); 
        }
    ARGUMENTOS DOIS_PONTOS TIPO PONTO_VIRGULA 
        {   
            simbolo_t *simbolo = adiciona_lista_argumentos_simbolo(tabela, $4, $2, escopo_atual-1); // -1 pq é o escopo anterior 
            simbolo->tipoValor = $6;
            addFuncao(output, simbolo, tabela);
            $$ = simbolo;
            imprimir_tabela(tabela); 
            if(PRINT) printf("Fim do cabeçalho de %s (escopo atual %d)\n", $2, escopo_atual);
        }
    | PROCEDURE ID 
        {
            simbolo_t *simbolo = novo_simbolo($2, T_PROCEDIMENTO, escopo_atual);
            inserir_simbolo(simbolo, tabela); 
            escopo_atual++; 
            imprimir_tabela(tabela); 
        }
    ARGUMENTOS PONTO_VIRGULA 
        {
            simbolo_t *simbolo = adiciona_lista_argumentos_simbolo(tabela, $4, $2, escopo_atual-1); // -1 pq é o escopo anterior
            simbolo->tipoValor = T_VAZIO;
            addFuncao(output, simbolo, tabela);
            $$ = simbolo;
            imprimir_tabela(tabela);
            if(PRINT) printf("Fim do cabeçalho de %s (escopo atual %d)\n", $2, escopo_atual);
        }
    ;

ARGUMENTOS: ABRE_PARENTESES LISTA_DE_PARAMETROS FECHA_PARENTESES { $$ = $2; }
    | { $$ = NULL; }
    ;

LISTA_DE_PARAMETROS:
    LISTA_DE_IDENTIFICADORES DOIS_PONTOS TIPO
        { 
            atualiza_tipo_simbolos($1, $3, V_PARAMETRO);
            insere_simbolos_ts(tabela, $1);
            $$ = adiciona_lista_argumentos(NULL, $1);
        }
    | VAR LISTA_DE_IDENTIFICADORES DOIS_PONTOS TIPO
        {
            atualiza_tipo_simbolos($2, $4, V_VAR);
            insere_simbolos_ts(tabela, $2);
            $$ = adiciona_lista_argumentos(NULL, $2);
        }
    | LISTA_DE_PARAMETROS PONTO_VIRGULA LISTA_DE_IDENTIFICADORES DOIS_PONTOS TIPO
        {
            atualiza_tipo_simbolos($3, $5, V_PARAMETRO);
            insere_simbolos_ts(tabela, $3);
            $$ = adiciona_lista_argumentos($1, $3);
        }
    | LISTA_DE_PARAMETROS PONTO_VIRGULA VAR LISTA_DE_IDENTIFICADORES DOIS_PONTOS TIPO
        {
            atualiza_tipo_simbolos($4, $6, V_VAR);
            insere_simbolos_ts(tabela, $4);
            $$ = adiciona_lista_argumentos($1, $4);
        }
    ;


ENUNCIADO_COMPOSTO: BEGIN_TOKEN { fprintf(output, ""); } ENUNCIADOS_OPCIONAIS END
                  ;

ENUNCIADOS_OPCIONAIS: LISTA_DE_ENUNCIADOS
                    |
                    ;

LISTA_DE_ENUNCIADOS: ENUNCIADO
                   | LISTA_DE_ENUNCIADOS PONTO_VIRGULA ENUNCIADO
                   ;

ENUNCIADO: VARIAVEL OPERADOR_ATRIBUICAO EXPRESSAO 
            {   
                atualiza_valor_tabela(tabela, $1, $3);
                if($1->tipoSimbolo == T_VARIAVEL && $1->tipoVariavel != V_PARAMETRO) {
                    store(output, $3, tabela, $1, escopo_atual, yylineno);
                }
                $1->alterado = 1;
            }
         | CHAMADA_DE_PROCEDIMENTO
         {

         }
         | VARIAVEL OPERADOR_ATRIBUICAO 
         | ENUNCIADO_COMPOSTO
         | IF EXPRESSAO
                {
                    addBranchIfElse(output, $2, $2->tmp);
                }  
            THEN 
                {
                    addBloco(output, $2->tmp, B_THEN); 
                } 
            ENUNCIADO { addBranchLabel(output, $2->tmp, BRANCH_END); } ELSE 
                {
                    addBloco(output, $2->tmp, B_ELSE); 
                } 
            ENUNCIADO 
                {
                    addBranchLabel(output, $2->tmp, BRANCH_END);
                    addBloco(output, $2->tmp, B_END); 
                }
         | WHILE 
                { 
                    $1->tmp = b_counter++; 
                    addBranchLabel(output, $1->tmp, BRANCH_COND);
                    addBloco(output, $1->tmp, B_WHILE_COND); 
                } 
            EXPRESSAO DO
                {
                    addBranchWhile(output, $3, $1->tmp);
                    addBloco(output, $1->tmp, B_WHILE_CORPO);
                } 
             ENUNCIADO
                {
                    addBranchLabel(output, $1->tmp, BRANCH_COND);
                    addBloco(output, $1->tmp, B_END);
                }
         ;

VARIAVEL: ID 
        { 
            simbolo_t *simbolo = buscar_simbolo($1, tabela, escopo_atual);
            if(!simbolo) {
                simbolo = buscar_simbolo($1, tabela, 0);
                if (!simbolo) {
                    fprintf(stderr, "\033[1;31mErro:\033[0m Variavel %s nao declarada (linha %d)\n", $1, yylineno);
                    exit(1);
                }
                $$ = simbolo;
            }
            $$ = simbolo;
        }
        ;

CHAMADA_DE_PROCEDIMENTO: ID
                    | ID ABRE_PARENTESES LISTA_DE_EXPRESSOES FECHA_PARENTESES 
                    {
                        
                        if(strcmp($1, "write") != 0 && strcmp($1, "read") != 0) {
                            simbolo_t *simbolo = buscar_simbolo($1, tabela, 0);
                            addChamadaFuncao(output, tabela, simbolo, $3, &t_counter, yylineno);
                        } else {
                            if(strcmp($1, "read") == 0) {
                                addRead(output, $3);
                            } else if(strcmp($1, "write") == 0) {
                                addWrite(output, $3, &t_counter);
                            }
                        }
                    }
                    ;

LISTA_DE_EXPRESSOES: EXPRESSAO 
                        { 
                            termo_t *novo_termo = $1;
                            if($1->simbolo != NULL)
                                novo_termo = load_valor(output, $1, escopo_atual, &t_counter);
                            $$ = insere_lista_termos(NULL, novo_termo);
                        }

                   | LISTA_DE_EXPRESSOES VIRGULA EXPRESSAO {
                        $$ = insere_lista_termos($1, $3);
                    }
                   ;

EXPRESSAO: EXPRESSAO_SIMPLES { $$ = $1; }
         | EXPRESSAO_SIMPLES OPERADOR_RELACIONAL EXPRESSAO_SIMPLES
            {
                termo_t *res = operacao_relacional(output, $1, $3, escopo_atual, &t_counter, $2, yylineno); 
                $$ = res; 
            }
         ;

EXPRESSAO_SIMPLES: TERMO { $$ = $1; }
                 | SINAL TERMO 
                    { 
                        if(strcmp($1, "-") == 0) {
                            termo_t *zero = malloc(sizeof(termo_t));
                            zero->tipoValor = $2->tipoValor;
                            zero->string = strdup("0");
                            zero->tmp = t_counter++;
                            espaco(output, escopo_atual);
                            fprintf(output, "; convertendo para negativo\n", NULL);
                            termo_t *res = operacao_numerica(output, zero, $2, escopo_atual, &t_counter, OP_SUBTRACAO, yylineno);
                            $$ = res; 
                        } else {
                            $$ = $2;
                        } 
                    }
                 | EXPRESSAO_SIMPLES MAIS EXPRESSAO_SIMPLES 
                 { 
                    termo_t *res = operacao_numerica(output, $1, $3, escopo_atual, &t_counter, OP_SOMA, yylineno); 
                    $$ = res; 
                }
                 | EXPRESSAO_SIMPLES MENOS EXPRESSAO_SIMPLES
                 {
                    termo_t *res = operacao_numerica(output, $1, $3, escopo_atual, &t_counter, OP_SUBTRACAO, yylineno); 
                    $$ = res; 
                 }
                 | EXPRESSAO_SIMPLES OR EXPRESSAO_SIMPLES
                 {
                    termo_t *res = operacao_numerica(output, $1, $3, escopo_atual, &t_counter, OP_OR, yylineno); 
                    $$ = res; 
                 }
                 ;

TERMO: FATOR { $$ = $1; }
     | TERMO OPERADOR_MULTIPLICATIVO FATOR
        {
            termo_t *res = operacao_numerica(output, $1, $3, escopo_atual, &t_counter, $2, yylineno); 
            $$ = res;    
        }
     ;

FATOR: ID
    {
        termo_t *termo;
        simbolo_t *simbolo;
        simbolo = buscar_simbolo($1, tabela, escopo_atual);
        if(!simbolo)
            simbolo = buscar_simbolo($1, tabela, 0);
        
        if (!simbolo) {
            fprintf(stderr, "\033[1;31mErro:\033[0m Variavel %s nao declarada (linha %d)\n", $1, yylineno);
            exit(1);
        }

        if (simbolo != NULL && simbolo->termo != NULL) {
            termo = simbolo->termo;
            $$ = termo;
        } else {
            termo = malloc(sizeof(termo_t));
            termo->simbolo = simbolo;
            termo->tipoValor = simbolo->tipoValor;
            termo->tmp = t_counter++;
            $$ = termo;
        }
    }
     | ID ABRE_PARENTESES LISTA_DE_EXPRESSOES FECHA_PARENTESES 
        {
            // criar função erro_declaracao
            simbolo_t *simbolo = buscar_simbolo($1, tabela, 0);
            if (!simbolo) {
                fprintf(stderr, "\033[1;31mErro:\033[0m Funcao %s nao declarada (linha %d)\n", $1, yylineno);
                exit(1);
            }
            //imprime lista de expressoes 
            for (lista_termos_t *lt = $3; lt != NULL; lt = lt->proximo) {
                if(PRINT){
                    if (lt->termo->tipoExpressao == E_RELACIONAL){
                        fprintf(stderr, "\033[1;31mErro:\033[0m Chamada de função inválida, expressão relacional identificada (linha %d)\n", yylineno);
                        exit(1);
                    } 
                }
            }
            $$ = addChamadaFuncao(output, tabela, simbolo, $3, &t_counter, yylineno);
        } 
     | NUM 
     {
        termo_t *termo = malloc(sizeof(termo_t));
        if(strchr($1, '.')) {
            termo->tipoValor = T_REAL;
        } else {
            termo->tipoValor = T_INTEIRO;
        }
        termo->tmp = t_counter++;
        termo->string = strdup($1);
        $$ = termo;
     }
     | ABRE_PARENTESES EXPRESSAO FECHA_PARENTESES { $$ = $2; }
     ;

SINAL: MAIS {$$ = $1; }
     | MENOS {$$ = $1; }
     ;

%%

int main(int argc, char ** argv) {
    output = fopen("output.ll", "w");

    for (int i = 0; i < TABLE_SIZE; i++)
        tabela[i] = NULL;

    if (argc == 2) {
        yyin = fopen(argv[1], "r");
        yylineno=1;
        yyparse();
    } else {
        fprintf(stderr, "Arquivo de entrada nao foi fornecido\n");
    }
    if(PRINT) printf("\n--------- Analise concluida com sucesso! ---------\n");
    fclose(output);
    return 0;
}

void yyerror(const char *s) {
  fprintf(stderr, "Erro na linha %d: %s\n", yylineno,s);
  exit(1);
}

