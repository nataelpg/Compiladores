#ifndef TRADUTOR_H
#define TRADUTOR_H

#include "tabela_simbolos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void store_valor(FILE *file, termo_t *expressao, simbolo_t **tabela);
void addFuncao(FILE *file, simbolo_t *simbolo, simbolo_t **tabela);
void addFuncaoArgs(FILE *file, lista_args_t *args, simbolo_t **tabela);
void addIf(FILE *file, simbolo_t **tabela);
void addWhile(FILE *file, int escopo, simbolo_t **tabela);
void addVarGlobal(FILE *file, lista_simbolos_t *lista);
void addChamadaFuncao(FILE *file, simbolo_t **tabela, simbolo_t *simbolo);

#endif