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

void addFuncao(FILE *file, simbolo_t *simbolo, simbolo_t **tabela){
    printf("Adicionando funcao... \n");
    simbolo_t* aux = simbolo;
    fprintf(file, "\n");
    if(aux->tipoValor == T_INTEIRO) {
        fprintf(file, "define i32 @%s (", aux->nome);
    } else {
        fprintf(file, "define double @%s (", aux->nome);
    }
    aux = aux->proximo;
}

void addFuncaoArgs(FILE *file, lista_args_t *args, simbolo_t **tabela){
    printf("Adicionando funcao... \n");
    lista_args_t* aux = args;
     while(aux) {
        if(aux->tipoValor == T_INTEIRO) {
            fprintf(file, "i32 %%%s", aux->nome);
        } else if(aux->tipoValor == T_REAL) {
            fprintf(file, "double %%%s", aux->nome);
        }
        aux = aux->proximo;
        if (aux)
            fprintf(file, ", ");
        else 
            fprintf(file, ")");
    }
}

void addChamadaFuncao(FILE *file, simbolo_t **tabela, simbolo_t *simbolo) {
    printf("Adicionando chamada de funcao\n");

    if(simbolo->tipoValor == T_INTEIRO) {
        fprintf(file, "call i32 @%s()", simbolo->nome);
    } else {
        fprintf(file, "call double @%s()", simbolo->nome);
    }

}


// void addAtribuicao(FILE *file, simbolo_t **tabela) {
//     printf("Adicionando atribuição\n");
//     fprintf(file, "call double @%s()", simbolo->nome);
// }


// void addFuncaoArgs(FILE *file, lista_args_t *args, simbolo_t **tabela){
//     printf("Adicionando funcao... \n");
//     lista_args_t* aux = args;
//      if (>){
        
//      }
// }
