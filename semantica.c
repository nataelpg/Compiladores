#include "semantica.h"

const char* tipo_to_string(int tipo) {
    switch(tipo) {
        case T_INTEIRO:  return "inteiro";
        case T_REAL:     return "real";
        default:         return "desconhecido";
    }
}

void verifica_tipo_args(lista_termos_t *lista_termos, simbolo_t *simbolo, FILE *file){
    lista_args_t *verifica_la = simbolo->lista_argumentos;
    lista_termos_t *verifica_lt = lista_termos;

    while(verifica_la && verifica_lt) {
        if(verifica_la->tipoValor != verifica_lt->termo->tipoValor) {
            fprintf(stderr,
                "\033[1;31mErro:\033[0m tipo de argumento incorreto na chamada da função %s. "
                "Esperado: %s, Recebido: %s\n",
                simbolo->nome, tipo_to_string(verifica_la->tipoValor), tipo_to_string(verifica_lt->termo->tipoValor));

            exit(1);
            return;
        }
        verifica_la = verifica_la->proximo;
        verifica_lt = verifica_lt->proximo;
    }
}

void verifica_num_args(lista_termos_t *lista_termos, simbolo_t *simbolo, FILE *file){
    int num_args = 0;
    lista_termos_t *aux_num = lista_termos;

    while(aux_num) {
        num_args++;
        aux_num = aux_num->proximo;
    }
    
    if(simbolo->lista_argumentos->num_args != num_args) {
        fprintf(stderr,
            "\033[1;31mErro:\033[0m número de argumentos incorreto na chamada da função %s. "
            "Esperado: %d, Recebido: %d\n",
            simbolo->nome, simbolo->lista_argumentos->num_args, num_args);

        exit(1);
        return;
    }
}

void verifica_tipo_atribuicao(FILE *file, int tipo_expressao, int tipo_variavel, simbolo_t *variavel) {
    if(tipo_variavel != tipo_expressao) {
        fprintf(stderr,
            "\033[1;35mWarning:\033[0m tipo incompatível na atribuição para a variável %s. "
            "Esperado: %s, Recebido: %s\n",
            variavel->nome, tipo_to_string(tipo_variavel), tipo_to_string(tipo_expressao));

        return;
    }
}

void verifica_tipo_op_num(FILE *file, int tipo1, int tipo2) {
    if(tipo1 != tipo2) {
        fprintf(stderr,
            "\033[1;35mWarning:\033[0m tipos diferentes na operação numérica. "
            "Operação entre: %s e %s\n", tipo_to_string(tipo1), tipo_to_string(tipo2));
        return;
    }
}

void verifica_tipo_op_rel(FILE *file, int tipo1, int tipo2) {
    if(tipo1 != tipo2) {
        fprintf(stderr,
            "\033[1;35mWarning:\033[0m comparação entre %s e %s\n", tipo_to_string(tipo1), tipo_to_string(tipo2));
        return;
    }
}
