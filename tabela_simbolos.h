#ifndef TABELA_SIMBOLOS_H
#define TABELA_SIMBOLOS_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef enum Tipo_e {T_INTEIRO, T_REAL, T_VAZIO} TipoValor;
typedef enum TipoSimbolo_e {T_VARIAVEL, T_FUNCAO, T_PROCEDIMENTO} TipoSimbolo;

#define TABLE_SIZE 1009

typedef struct simbolo {
    char *nome;
    TipoValor tipoValor;
    TipoSimbolo tipoSimbolo;
    struct simbolo *proximo;
    int escopo;
    struct lista_args *lista_argumentos;
} simbolo_t;

typedef struct lista_args {
    TipoValor tipo_valor;
    struct lista_args * proximo;
} lista_args_t;

typedef struct info_funcao {
    lista_args_t *lista_argumentos;
    int quantidadeArgumentos;
} info_funcao_t;

typedef struct lista_simbolos{
    simbolo_t * simbolo;
    struct lista_simbolos * proximo;
} lista_simbolos_t;

int hash(char *nome);
simbolo_t *buscar_simbolo(char *nome, simbolo_t **tabela);
simbolo_t *inserir_simbolo(simbolo_t *simbolo, simbolo_t **tabela);
void imprimir_tabela(simbolo_t **tabela);

void free_lista_simbolo(lista_simbolos_t * lista);
lista_simbolos_t *insere_lista_simbolos(lista_simbolos_t * lista, simbolo_t *simbolo);
void remove_simbolos_escopo(simbolo_t **tabela, int escopo);
simbolo_t *novo_simbolo3(char *nome, TipoSimbolo tipoSimbolo, int escopo);
simbolo_t *novo_simbolo_com_lista(char *nome, TipoSimbolo tipoSimbolo, int escopo, lista_args_t *lista);
void atualiza_tipo_simbolos(lista_simbolos_t *lista, TipoValor tipoValor);
void insere_simbolos_ts(simbolo_t **ts, lista_simbolos_t * lista);
void imprimir_lista_simbolo(lista_simbolos_t * lista);

void imprime_lista_argumentos(lista_args_t *lista);
lista_args_t *adiciona_lista_argumentos(lista_simbolos_t *lista_simbolos, TipoValor tipoValor);

#endif