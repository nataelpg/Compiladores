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

    fprintf(file, "\n", NULL);

}

void addFuncao(FILE *file, simbolo_t *simbolo, simbolo_t **tabela){
    printf("Adicionando funcao... \n");
    if(simbolo->tipoValor == T_INTEIRO) {
        fprintf(file, "define i32 @%s (", simbolo->nome);
    } else {
        fprintf(file, "define double @%s (", simbolo->nome);
    }

    addFuncaoArgs(file, simbolo);

    fprintf(file, " {\n", NULL);
    fprintf(file, "entry:\n", NULL);
}

void addFuncaoArgs(FILE *file, simbolo_t *simbolo){
    printf("Adicionando funcao... \n");
    lista_args_t* aux = simbolo->lista_argumentos;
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


void store_valor(FILE *file, termo_t *expressao, simbolo_t **tabela, simbolo_t *variavel, int escopo) {
    printf("Adicionando atribuição\n");

    if(expressao == NULL) {
        printf("-- Expressao nula na atribuicao\n");
        return;
    }

    espaco(file, escopo);
    
    if (expressao->string == NULL) {
        if (expressao->tipoValor == T_INTEIRO) {
            fprintf(file, "store i32 %%tmp%d, i32* %%%s\n", expressao->tmp, variavel->nome);
        } else if (expressao->tipoValor == T_REAL) {
            fprintf(file, "store double %%tmp%d, double* %%%s\n", expressao->tmp, variavel->nome);
        }
    } else {
        if (expressao->tipoValor == T_INTEIRO) {
            fprintf(file, "store i32 %s, i32* %%%s\n", expressao->string, variavel->nome);
        } else if (expressao->tipoValor == T_REAL) {
            fprintf(file, "store double %s, double* %%%s\n", expressao->string, variavel->nome);
        }
    }
}

termo_t *store_add(FILE *file, termo_t *termo1, termo_t *termo2, int escopo, int *t_counter) {
    
    // Cria símbolo temporário para o resultado
    termo_t *resultado = malloc(sizeof(termo_t));
    resultado->tipoExpressao = E_COMPOSTA;
    resultado->tmp = *t_counter++;
    printf("Adicionando operação de soma\n");


    // Se for variável global, precisa carregar o valor primeiro
    if(termo1->simbolo != NULL && termo1->simbolo->escopo == 0) {
        load_valor(file, termo1, escopo, t_counter);
    }
    if(termo2->simbolo != NULL && termo2->simbolo->escopo == 0) {
        load_valor(file, termo2, escopo, t_counter);
    }

    espaco(file, escopo);

    if(termo1->tipoValor == T_REAL || termo2->tipoValor == T_REAL) {
        fprintf(file, "%%tmp%d = fadd double ", resultado->tmp);
        resultado->tipoValor = T_REAL;
    } else {
        fprintf(file, "%%tmp%d = add i32 ", resultado->tmp);
        resultado->tipoValor = T_INTEIRO;
    }

    if (termo1->tipoValor == T_INTEIRO) {
        if(termo1->simbolo != NULL) {
            fprintf(file, "%%%s,", termo1->simbolo->nome);
        }
        else if (termo1->string == NULL) {
            fprintf(file, "%%tmp%d, ", termo1->tmp);
        } else {
            fprintf(file, "%s, ", termo1->string);
        }
    }else if (termo1->tipoValor == T_REAL) {
        if(termo1->simbolo != NULL) {
            fprintf(file, "%%%s,", termo1->simbolo->nome);
        }
        else if (termo1->string == NULL) {
            fprintf(file, "%%tmp%d, ", termo1->tmp);
        } else {
            fprintf(file, "%s, ", termo1->string);
        }
    }
    if (termo2->tipoValor == T_INTEIRO) {
        if(termo2->simbolo != NULL) {
            fprintf(file, "%%%s", termo2->simbolo->nome);
        }
        else if (termo2->string == NULL) {
            fprintf(file, "%%tmp%d", termo2->tmp);
        } else {
            fprintf(file, "%s", termo2->string);
        }
    }else if (termo2->tipoValor == T_REAL) {
        if(termo2->simbolo != NULL) {
            fprintf(file, "%%%s", termo2->simbolo->nome);
        }
        else if (termo2->string == NULL) {
            fprintf(file, "%%tmp%d", termo2->tmp);
        } else {
            fprintf(file, "%s", termo2->string);
        }
    }
    fprintf(file, "\n", NULL);
    printf("Resultado da soma está em %%tmp%d\n", resultado->tmp);
    return resultado;
}

void fimFuncao(FILE *file, simbolo_t *simbolo, int escopo) {
    espaco(file, escopo);
    if(simbolo->tipoValor == T_INTEIRO) {
        fprintf(file, "ret i32 %s", simbolo->valor);
    } else if(simbolo->tipoValor == T_REAL) {
        fprintf(file, "ret double %s", simbolo->valor);
    }
    fprintf(file, "\n}\n", NULL);
}

void load_valor(FILE *file, termo_t *termo, int escopo, int *t_counter) {
    printf("Adicionando load de valor\n");
    
    if(termo->simbolo == NULL) {
        return;
    }

    espaco(file, escopo);

    if (termo->tipoValor == T_INTEIRO) {
        fprintf(file, "%%tmp%d = load i32, i32* %%%s\n", termo->tmp, termo->simbolo->nome);
    } else if (termo->tipoValor == T_REAL) {
        fprintf(file, "%%tmp%d = load double, double* %%%s\n", termo->tmp, termo->simbolo->nome);
    }
}

void atualiza_valor_tabela(simbolo_t **tabela, simbolo_t *variavel, termo_t *expressao) {
    if(variavel == NULL || expressao == NULL) {
        printf("-- Variavel ou expressao nula na atualizacao da tabela\n");
        return;
    }

    simbolo_t *funcao = buscar_simbolo(variavel->nome, tabela, variavel->escopo-1);
    if(funcao != NULL) {
        printf("Atualizando valor de retorno da funcao %s\n", funcao->nome);
        char buffer[64];
        sprintf(buffer, "%%tmp%d", expressao->tmp);
        funcao->valor = strdup(buffer);
    }
}


// void addFuncaoArgs(FILE *file, lista_args_t *args, simbolo_t **tabela){
//     printf("Adicionando funcao... \n");
//     lista_args_t* aux = args;
//      if (>){
        
//      }
// }




// ----------- AUXILIARES -----------

void espaco(FILE *file, int escopo) {
    for (int i=0; i<escopo; i++) {
        fprintf(file, "    ", NULL);
    }
}
