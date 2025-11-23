#ifndef TRADUTOR_H
#define TRADUTOR_H

#include "tabela_simbolos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void addCabecalho(FILE *file);
void store(FILE *file, termo_t *expressao, simbolo_t **tabela, simbolo_t *variavel, int escopo, int yylineno, int *t_counter);
termo_t *operacao_numerica(FILE *file, termo_t *termo1, termo_t *termo2, int escopo, int *t_counter, TipoOperacao tipoOperacao, int yylineno);
void addFuncao(FILE *file, simbolo_t *simbolo, simbolo_t **tabela);
void addFuncaoArgs(FILE *file, simbolo_t *simbolo);
void addIf(FILE *file, simbolo_t **tabela);
void addWhile(FILE *file, int escopo, simbolo_t **tabela);
void addVar(FILE *file, lista_simbolos_t *lista, int escopo);
termo_t *addChamadaFuncao(FILE *file, simbolo_t **tabela, simbolo_t *simbolo, lista_termos_t *lista_termos, int *t_counter, int yylineno);
termo_t *load_valor(FILE *file, termo_t *termo, int escopo, int *t_counter);
void espaco(FILE *file, int escopo);

void fimFuncao(FILE *file, simbolo_t *simbolo, int escopo);
void atualiza_valor_tabela(simbolo_t **tabela, simbolo_t *variavel, termo_t *expressao);
termo_t *convert_int_to_real(FILE *file, termo_t *termo_int, int escopo, int *t_counter);
termo_t *convert_real_to_int(FILE *file, termo_t *termo_double, int escopo, int *t_counter);

termo_t *operacao_relacional(FILE *file, termo_t *termo1, termo_t *termo2, int escopo, int *t_counter, TipoOperacao tipoOperacao, int yylineno);

void addMain(FILE *file);
void addEnd(FILE *file);

void addBloco(FILE *file, int b_counter, TipoBloco tipoBloco);
void addBranchLabel(FILE *file, int b_counter, TipoBranch tipoBranch);
void addBranchIfElse(FILE *file, termo_t *termo, int b_counter);
void addBranchWhile(FILE *file, termo_t *termo, int b_counter);
void addArgumentoFuncao(FILE *file, termo_t *termo);
termo_t *addAtribuicaoFuncao(FILE *file, simbolo_t *simbolo, int *t_counter);

void addRead(FILE *file, lista_termos_t *lista_termos);
void addWrite(FILE *file, lista_termos_t *lista_termos, int *t_counter);
void imprimeTermoOperacao(FILE *file, termo_t *termo, int pos, int *t_counter);
void addRetornoFuncao(FILE *file, termo_t *termo, simbolo_t *simbolo, int escopo, int *t_counter, int yylineno);

#endif