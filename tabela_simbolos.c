#include "tabela_simbolos.h"

int hash(char *nome) {
    unsigned int hash = 0;
    while (*nome) {
        hash = (hash << 5) + *nome++;
    }
    return hash % 211;
}

simbolo_t *buscar_simbolo(char *nome, simbolo_t **tabela) {
    int index = hash(nome);
    simbolo_t *atual = tabela[index];
    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

simbolo_t *inserir_simbolo(char *nome, TipoValor tipoValor, TipoSimbolo tipoSimbolo, simbolo_t **tabela) {
    int index = hash(nome) % TABLE_SIZE;
    simbolo_t *novo = (simbolo_t *)malloc(sizeof(simbolo_t));
    novo->nome = strdup(nome);
    novo->tipoValor = tipoValor;
    novo->tipoSimbolo = tipoSimbolo;
    novo->proximo = tabela[index];
    tabela[index] = novo;
    return novo;
}

void imprimir_tabela(simbolo_t **tabela) {
    printf("Tabela de Simbolos:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        simbolo_t *atual = tabela[i];
        while (atual != NULL) {
            printf("Nome: %s, TipoValor: %d, TipoSimbolo: %d\n", atual->nome, atual->tipoValor, atual->tipoSimbolo);
            atual = atual->proximo;
        }
    }
}


// --------------------------------------------------

lista_simbolos_t * insere_lista_simbolos(lista_simbolos_t * lista, simbolo_t * simbolo){
    lista_simbolos_t *aux, *novo = malloc(sizeof(lista_simbolos_t));
    novo->simbolo = simbolo;
    novo->proximo = NULL;
    if(lista == NULL){
        return novo;
    }
    aux = lista;
    while(aux->proximo != NULL)
        aux = aux->proximo;
    aux->proximo = novo;
    return lista;
}

simbolo_t *novo_simbolo3(char *nome, TipoSimbolo tipoSimbolo, int escopo){
    simbolo_t * novo = malloc(sizeof(simbolo_t));
    novo->nome = nome;
    novo->tipoSimbolo = tipoSimbolo;
    novo->escopo = escopo;
    return novo;
}

void atualiza_tipo_simbolos(lista_simbolos_t * lista, TipoValor tipoValor){
    while(lista != NULL){
        lista->simbolo->tipoValor = tipoValor;
        lista = lista->proximo;
    }
}

void free_lista_simbolo(lista_simbolos_t * lista){
    lista_simbolos_t * aux;
    while(lista != NULL){
        aux = lista;
        lista = lista->proximo;
        free(aux);
    }
}

void insere_simbolos_ts(simbolo_t **ts, lista_simbolos_t * lista) {
    lista_simbolos_t * aux = lista;
    while(aux != NULL){
        inserir_simbolo(aux->simbolo->nome , aux->simbolo->tipoValor, aux->simbolo->tipoSimbolo, ts);
        aux = aux->proximo;
    }
    free_lista_simbolo(lista);
    return;
}