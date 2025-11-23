#ifndef SEMANTICA_H
#define SEMANTICA_H

#include "tabela_simbolos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char* tipo_to_string(int tipo);
void verifica_num_args(lista_termos_t *lista_termos, simbolo_t *simbolo, FILE *file, int yylineno);
void verifica_tipo_args(lista_termos_t *lista_termos, simbolo_t *simbolo, FILE *file, int yylineno);
void verifica_tipo_atribuicao(FILE *file, int tipo_expressao, int tipo_variavel, simbolo_t *variavel, int yylineno);
void verifica_tipo_op_num(FILE *file, int tipo1, int tipo2, int yylineno);
void verifica_tipo_op_rel(FILE *file, int tipo1, int tipo2, int yylineno);
void verifica_mod_div(FILE *file, int tipo1, int tipo2, int yylineno);
void verifica_divisao_real(FILE *file, int tipo1, int tipo2, int yylineno);
void erro_declaracao(char *nome, int yylineno);
void variavel_duplicada(char *nome, int yylineno);
#endif