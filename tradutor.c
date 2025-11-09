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
        fprintf(file, "call i32 @%s()\n", simbolo->nome);
    } else {
        fprintf(file, "call double @%s()\n", simbolo->nome);
    }
}


void store_valor(FILE *file, termo_t *expressao, simbolo_t **tabela) {
    printf("Adicionando atribuição\n");
    
    if (expressao->string == NULL) {    
        if (expressao->tipoValor == T_INTEIRO) {
            fprintf(file, "store i32 %%tmp%d, i32* %%%s\n", expressao->tmp, expressao->simbolo->nome);
        } else if (expressao->tipoValor == T_REAL) {
            fprintf(file, "store double %%tmp%d, double* %%%s\n", expressao->tmp, expressao->simbolo->nome);
        }
    } else {
        if (expressao->tipoValor == T_INTEIRO) {
            fprintf(file, "store i32 %s, i32* %%%s\n", expressao->string, expressao->simbolo->nome);
        } else if (expressao->tipoValor == T_REAL) {
            fprintf(file, "store double %s, double* %%%s\n", expressao->string, expressao->simbolo->nome);
        }
    }
}


// void addFuncaoArgs(FILE *file, lista_args_t *args, simbolo_t **tabela){
//     printf("Adicionando funcao... \n");
//     lista_args_t* aux = args;
//      if (>){
        
//      }
// }
