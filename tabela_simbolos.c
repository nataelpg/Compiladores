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

simbolo_t *inserir_simbolo(simbolo_t *simbolo, simbolo_t **tabela) {
    simbolo_t *existente = buscar_simbolo(simbolo->nome, tabela);
    if (existente != NULL && existente->escopo == simbolo->escopo) {
        // Simbolo ja existe no mesmo escopo
        char error_msg[256];
        sprintf(error_msg, "Erro: Simbolo '%s' ja declarado no mesmo escopo.", simbolo->nome);
    }
    int index = hash(simbolo->nome)% TABLE_SIZE;
    simbolo->proximo = tabela[index];
    tabela[index] = simbolo;
    return simbolo;
}

void imprimir_tabela(simbolo_t **tabela) {
    printf("==================== TABELA DE SIMBOLOS ====================\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        simbolo_t *atual = tabela[i];
        while (atual != NULL) {
            printf("Nome: %s, TipoValor: %d, TipoSimbolo: %d, Escopo: %d\n", atual->nome, atual->tipoValor, atual->tipoSimbolo, atual->escopo);
            if(atual->lista_argumentos) {
                imprime_lista_argumentos(atual->lista_argumentos);
            }
            atual = atual->proximo;
        }
    }

    printf("\n\n");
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

// remove simbolos do mesmo escopo da tabela de simbolos
void remove_simbolos_escopo(simbolo_t **tabela, int escopo) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        simbolo_t *atual = tabela[i];
        simbolo_t *anterior = NULL;
        while (atual != NULL) {
            if (atual->escopo == escopo) {
                if (anterior == NULL) {
                    tabela[i] = atual->proximo;
                    free(atual);
                    atual = tabela[i];
                } else {
                    anterior->proximo = atual->proximo;
                    free(atual);
                    atual = anterior->proximo;
                }
            } else {
                anterior = atual;
                atual = atual->proximo;
            }
        }
    }
}

simbolo_t *novo_simbolo3(char *nome, TipoSimbolo tipoSimbolo, int escopo){
    simbolo_t * novo = malloc(sizeof(simbolo_t));
    novo->nome = nome;
    novo->tipoSimbolo = tipoSimbolo;
    novo->escopo = escopo;
    return novo;
}

simbolo_t *novo_simbolo_com_lista(char *nome, TipoSimbolo tipoSimbolo, int escopo, lista_args_t *lista){
    simbolo_t * novo = malloc(sizeof(simbolo_t));
    novo->nome = nome;
    novo->tipoSimbolo = tipoSimbolo;
    novo->escopo = escopo;
    novo->lista_argumentos = lista;
    return novo;
}

simbolo_t *novo_simbolo4(char *nome, TipoValor tipoValor, TipoSimbolo tipoSimbolo, int escopo){
    simbolo_t * novo = malloc(sizeof(simbolo_t));
    novo->nome = nome;
    novo->tipoValor = tipoValor;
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
        inserir_simbolo(aux->simbolo, ts);
        aux = aux->proximo;
    }
    return;
}


// -------------------------------------------
lista_args_t *adiciona_lista_argumentos(lista_simbolos_t *lista_simbolos, TipoValor tipoValor) {
    if(!lista_simbolos) {
        return NULL;
    }

    lista_args_t *lista_argumentos = malloc(sizeof(lista_args_t));
    lista_argumentos->tipo_valor = lista_simbolos->simbolo->tipoValor;

    lista_args_t *aux_la = lista_argumentos;
    lista_simbolos_t *aux_ls = lista_simbolos;
    aux_ls = aux_ls->proximo;
    while(aux_ls) {
        aux_la->proximo = malloc(sizeof(lista_args_t));
        aux_la->proximo->tipo_valor = aux_ls->simbolo->tipoValor;
        aux_la = aux_la->proximo;
        aux_ls = aux_ls->proximo;
    }
    
    return lista_argumentos;
}

void imprime_lista_argumentos(lista_args_t *lista) {
    lista_args_t *aux = lista;
    int count = 0;
    while(aux) {
        printf("---- Arg %d, Tipo: %d\n", count, aux->tipo_valor);
        count++;
        aux = aux->proximo;
    }
}