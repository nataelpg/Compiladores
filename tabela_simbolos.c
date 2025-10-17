#ifndef TABELA_SIMBOLOS_H
#define TABELA_SIMBOLOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum Tipo_e {INTEIRO, REAL} Tipo;
typedef enum TipoSimbolo_e {VARIAVEL, FUNCAO, PROCEDIMENTO} TipoSimbolo;

struct simbolo {
    char * lexema;
    Tipo tipo;
    TipoSimbolo tipo_simb;
    int escopo;
    struct lista_args * args;
};

struct lista_args {
    Tipo tipo;
    struct lista_args * proximo;
};

struct lista_simbolo{
    struct simbolo * simb;
    struct lista_simbolo * proximo;
};

struct tabela_simbolos {
    struct simbolo * simb;
    struct tabela_simbolos * proximo;
};

#endif