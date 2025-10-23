#ifndef TABELA_SIMBOLOS_H
#define TABELA_SIMBOLOS_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef enum Tipo_e {T_INTEIRO, T_REAL, T_VAZIO} TipoValor;
typedef enum TipoSimbolo_e {T_VARIAVEL, T_FUNCAO} TipoSimbolo;

#define TABLE_SIZE 1009

typedef struct simbolo {
    char *nome;
    TipoValor tipoValor;
    TipoSimbolo tipoSimbolo;
    struct simbolo *proximo;
} simbolo_t;

int hash(char *nome);
simbolo_t *buscar_simbolo(char *nome, simbolo_t **tabela);
simbolo_t *inserir_simbolo(char *nome, TipoValor tipoValor, TipoSimbolo tipoSimbolo, simbolo_t **tabela);
void imprimir_tabela(simbolo_t **tabela);

#endif