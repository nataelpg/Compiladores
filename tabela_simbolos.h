#ifndef TABELA_SIMBOLOS_H
#define TABELA_SIMBOLOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum Tipo_e {INTEIRO, REAL} Tipo;
typedef enum TipoSimbolo_e {VARIAVEL, FUNCAO, PROCEDIMENTO} TipoSimbolo;

typedef struct simbolo {
    char * lexema;
    Tipo tipo;
    TipoSimbolo tipo_simb;
    int escopo;
    lista_args_t *args;
} simbolo_t;

typedef struct lista_args {
    Tipo tipo;
    lista_args_t *proximo;
} lista_args_t;

typedef struct lista_simbolo {
    simbolo_t *simb;
    lista_simbolo_t *proximo;
} lista_simbolo_t;

typedef struct tabela_simbolos {
    simbolo_t *simb;
    tabela_simbolos_t *proximo;
} tabela_simbolos_t;

simbolo_t *novo_simbolo1(char *lexema, TipoSimbolo tipo_simb, int escopo);
simbolo_t *novo_simbolo2(char *lexema, TipoSimbolo tipo_simb, int escopo, Tipo tipo);

lista_simbolo_t *insere_lista_simbolo(lista_simbolo_t *lista, simbolo_t *novo);
tabela_simbolos_t *insere_tabela_simbolos(tabela_simbolos_t *tabela, simbolo_t *novo);
simbolo_t *busca_simbolo(tabela_simbolos_t *tabela, char *lexema, int escopo);
void free_lista_simbolo(lista_simbolo_t *lista);
void free_tabela_simbolos(tabela_simbolos_t *tabela);

#endif