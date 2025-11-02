#ifndef TRADUTOR_H
#define TRADUTOR_H

#include "tabela_simbolos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void addIf(FILE *file, int escopo, simbolo_t **tabela);
void addWhile(FILE *file, int escopo, simbolo_t **tabela);
void addVarGlobal(FILE *file, lista_simbolos_t *lista);

#endif