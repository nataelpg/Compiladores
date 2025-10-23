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
