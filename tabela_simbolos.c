#include "tabela_simbolos.h"

simbolo_t *novo_simbolo1(char *lexema, TipoSimbolo tipo_simb, int escopo){
    simbolo_t * novo = malloc(sizeof(simbolo_t));
    novo->lexema = lexema;
    novo->tipo_simb = tipo_simb;
    novo->escopo = escopo;
    return novo;
}
simbolo_t *novo_simbolo2(char *lexema, TipoSimbolo tipo_simb, int escopo, Tipo tipo){
    simbolo_t * novo = malloc(sizeof(simbolo_t));
    novo->lexema = lexema;
    novo->tipo_simb = tipo_simb;
    novo->escopo = escopo;
    novo->tipo = tipo;
    return novo;
}

lista_simbolo_t *insere_lista_simbolo(lista_simbolo_t *lista, simbolo_t *novo){
    //adiciona no final da lista 
    lista_simbolo_t* novo_no, *aux;
    novo_no = malloc(sizeof(lista_simbolo_t));
    novo_no->simb = novo;
    novo_no->proximo = NULL;
    if (lista == NULL) {
        return novo_no;
    }
    aux = lista;
    while (aux->proximo != NULL) {
        aux = aux->proximo;
    }
    aux->proximo = novo_no;
    return lista;
}