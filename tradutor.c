#include "tradutor.h"

void addVarGlobal(FILE *file, lista_simbolos_t *lista) {
    printf("Adicionando variáveis globais... \n");
    lista_simbolos_t * aux = lista;
    while(aux) {
        if(aux->simbolo->tipoValor == T_INTEIRO) {
            fprintf(file, "@%s = global i32 0\n", aux->simbolo->nome);
        } else if(aux->simbolo->tipoValor == T_REAL) {
            fprintf(file, "@%s = global double 0.0\n", aux->simbolo->nome);
        }
        aux = aux->proximo;
    }

}
