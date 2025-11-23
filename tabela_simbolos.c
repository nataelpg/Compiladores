#include "tabela_simbolos.h"

int hash(char *nome) {
    unsigned int hash = 0;
    while (*nome) {
        hash = (hash << 5) + *nome++;
    }
    return hash % 211;
}

simbolo_t *buscar_simbolo(char *nome, simbolo_t **tabela, int escopo) {
    int index = hash(nome);
    simbolo_t *atual = tabela[index];
    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0 && atual->escopo == escopo) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

simbolo_t *inserir_simbolo(simbolo_t *simbolo, simbolo_t **tabela) {
    simbolo_t *existente = buscar_simbolo(simbolo->nome, tabela, simbolo->escopo);
    if (existente != NULL) {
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
    if(PRINT == 1) printf("==================== TABELA DE SIMBOLOS ====================\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        simbolo_t *atual = tabela[i];
        while (atual != NULL) {
            if(PRINT == 1) printf("Nome: %s, TipoValor: %d, TipoSimbolo: %d, Escopo: %d\n", atual->nome, atual->tipoValor, atual->tipoSimbolo, atual->escopo);
            if(atual->lista_argumentos) {
                imprime_lista_argumentos(atual->lista_argumentos);
            }
            atual = atual->proximo;
        }
    }

    if(PRINT == 1) printf("\n\n");
}

lista_termos_t *insere_lista_termos(lista_termos_t* lista, termo_t * termo){
    if(PRINT == 1) printf("Inserindo termo na lista de termos\n");

    if(lista == NULL || lista->termo == NULL){
        if(PRINT == 1) printf("Criando nova lista de termos na insercao\n");
        lista_termos_t * novo = malloc(sizeof(lista_termos_t));
        novo->termo = termo;
        novo->proximo = NULL;
        return novo;
    }
    lista_termos_t * aux = lista;
    while(aux->proximo != NULL) {
        aux = aux->proximo;
    }
    lista_termos_t * novo = malloc(sizeof(lista_termos_t));
    novo->termo = termo;
    novo->proximo = NULL;
    aux->proximo = novo;
    return lista;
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

simbolo_t *novo_simbolo(char *nome, TipoSimbolo tipoSimbolo, int escopo){
    simbolo_t * novo = malloc(sizeof(simbolo_t));
    novo->nome = nome;
    novo->tipoSimbolo = tipoSimbolo;
    novo->escopo = escopo;
    return novo;
}

void atualiza_tipo_simbolos(lista_simbolos_t * lista, TipoValor tipoValor, TipoVariavel tipoVariavel){
    while(lista != NULL){
        lista->simbolo->tipoValor = tipoValor;
        lista->simbolo->tipoVariavel = tipoVariavel;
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
lista_args_t* adiciona_lista_argumentos(lista_args_t *lista_argumentos_merge, lista_simbolos_t *lista_simbolos) 
{
    if (!lista_simbolos)
        return lista_argumentos_merge;

    // Criar a nova lista de argumentos correspondente aos símbolos recebidos
    lista_args_t *novo_inicio = NULL;
    lista_args_t *novo_fim = NULL;

    lista_simbolos_t *aux_ls = lista_simbolos;
    int count = 0;

    while (aux_ls) {
        lista_args_t *novo = malloc(sizeof(lista_args_t));
        novo->tipoValor = aux_ls->simbolo->tipoValor;
        novo->tipoVariavel = aux_ls->simbolo->tipoVariavel;
        novo->nome = strdup(aux_ls->simbolo->nome);
        novo->proximo = NULL;

        if (!novo_inicio)
            novo_inicio = novo;
        else
            novo_fim->proximo = novo;

        novo_fim = novo;
        aux_ls = aux_ls->proximo;
        count++;
    }

    if (!lista_argumentos_merge) {
        novo_inicio->num_args = count;
        return novo_inicio;
    }

    lista_args_t *aux = lista_argumentos_merge;
    while (aux->proximo)
        aux = aux->proximo;

    aux->proximo = novo_inicio;

    lista_argumentos_merge->num_args += count;

    return lista_argumentos_merge;
}

void imprime_lista_argumentos(lista_args_t *lista) {
    lista_args_t *aux = lista;
    int count = 0;
    while(aux) {
        if(PRINT == 1) printf("---- Arg %d, Tipo: %d, Nome: %s\n", count, aux->tipoValor, aux->nome);
        count++;
        aux = aux->proximo;
    }
}

simbolo_t *adiciona_lista_argumentos_simbolo(simbolo_t **tabela, lista_args_t *lista, char *nome, int escopo) {
    simbolo_t *simbolo = buscar_simbolo(nome, tabela, escopo);
    if(simbolo)
        simbolo->lista_argumentos = lista;
    return simbolo;
}