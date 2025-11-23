#ifndef TABELA_SIMBOLOS_H
#define TABELA_SIMBOLOS_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define PRINT 0

typedef enum Tipo_e {T_INTEIRO, T_REAL, T_VAZIO} TipoValor;
typedef enum TipoSimbolo_e {T_VARIAVEL, T_FUNCAO, T_PROCEDIMENTO} TipoSimbolo;
typedef enum TipoExpressao_e {E_NUMERICA, E_RELACIONAL} TipoExpressao;
typedef enum TipoVariavel_e {V_VAR, V_GLOBAL, V_PARAMETRO} TipoVariavel;
typedef enum TipoOperacao_e {OP_SOMA, OP_SUBTRACAO, OP_OR, 
    OP_MULTIPLICACAO, OP_DIV, OP_MOD, OP_AND, OP_DIVISAO, 
    OP_IGUAL, OP_DIFERENTE, OP_MENOR, OP_MENOR_IGUAL, OP_MAIOR, OP_MAIOR_IGUAL} TipoOperacao;

typedef enum TipoBloco_e {B_THEN, B_ELSE, B_WHILE_COND, B_WHILE_CORPO, B_END} TipoBloco;
typedef enum TipoBranch_e {BRANCH_END, BRANCH_COND, BRANCH_CORPO} TipoBranch;

#define TABLE_SIZE 1009

typedef struct simbolo {
    char *nome;
    TipoValor tipoValor;
    TipoSimbolo tipoSimbolo;
    TipoVariavel tipoVariavel;
    struct simbolo *proximo;
    int escopo;
    char *valor;
    struct lista_args *lista_argumentos;
    struct termo *termo;
    int alterado;
    int stored;
    struct termo *termoRetornoFuncao;
} simbolo_t;

typedef struct lista_args {
    TipoValor tipoValor;
    TipoVariavel tipoVariavel;
    char* nome;
    int num_args;
    struct lista_args * proximo;
} lista_args_t;

typedef struct lista_simbolos{
    simbolo_t * simbolo;
    struct lista_simbolos * proximo;
} lista_simbolos_t;


typedef struct termo {
    TipoValor tipoValor;
    simbolo_t *simbolo;
    int tmp;
    char *string;
    TipoExpressao tipoExpressao;
    int stored;
} termo_t;

typedef struct lista_termos{
    termo_t * termo;
    struct lista_termos * proximo;
} lista_termos_t;

typedef struct bloco {
    int tmp;
}bloco_t;

int hash(char *nome);
simbolo_t *buscar_simbolo(char *nome, simbolo_t **tabela, int escopo);
simbolo_t *inserir_simbolo(simbolo_t *simbolo, simbolo_t **tabela);
void imprimir_tabela(simbolo_t **tabela);

void free_lista_simbolo(lista_simbolos_t * lista);
lista_simbolos_t *insere_lista_simbolos(lista_simbolos_t * lista, simbolo_t *simbolo);
void remove_simbolos_escopo(simbolo_t **tabela, int escopo);
simbolo_t *novo_simbolo(char *nome, TipoSimbolo tipoSimbolo, int escopo);
void atualiza_tipo_simbolos(lista_simbolos_t *lista, TipoValor tipoValor, TipoVariavel tipoVariavel);
void insere_simbolos_ts(simbolo_t **ts, lista_simbolos_t * lista);
void imprimir_lista_simbolo(lista_simbolos_t * lista);
lista_termos_t *insere_lista_termos(lista_termos_t* lista, termo_t * termo);

void imprime_lista_argumentos(lista_args_t *lista);
lista_args_t *adiciona_lista_argumentos(lista_args_t *lista_argumentos_merge, lista_simbolos_t *lista_simbolos);
simbolo_t *adiciona_lista_argumentos_simbolo(simbolo_t **tabela, lista_args_t *lista, char *nome, int escopo);

#endif