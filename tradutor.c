#include "tradutor.h"
#include "semantica.h"
#include "tabela_simbolos.h"

void addCabecalho(FILE *file) {
    fprintf(file, "declare i32 @printf(ptr noundef, ...)\n");
    fprintf(file, "declare i32 @__isoc99_scanf(ptr noundef, ...)\n\n");

    fprintf(file, "@read_int = private unnamed_addr constant [3 x i8] c\"%%d\\00\", align 1\n");
    fprintf(file, "@write_int = private unnamed_addr constant [4 x i8] c\"%%d\\0A\\00\", align 1\n\n");

    fprintf(file, "@read_float = private unnamed_addr constant [3 x i8] c\"%%f\\00\", align 1\n");
    fprintf(file, "@write_float = private unnamed_addr constant [4 x i8] c\"%%f\\0A\\00\", align 1\n\n");
}

void addRead(FILE *file, lista_termos_t *lista_termos) {
    if(lista_termos == NULL)
        return;
    
    termo_t * termo = lista_termos->termo;
    if(PRINT == 1) printf("Adicionando read, termo %d\n", termo->tmp);

    if(termo->simbolo->escopo == 0) {
        if(termo->simbolo->tipoValor == T_INTEIRO)
            fprintf(file, "call i32 (ptr, ...) @__isoc99_scanf(ptr @read_int, ptr @%s)\n", termo->simbolo->nome);
        else if(termo->simbolo->tipoValor == T_REAL)
            fprintf(file, "call i32 (ptr, ...) @__isoc99_scanf(ptr @read_float, ptr @%s)\n", termo->simbolo->nome);
    } else {
        if(termo->simbolo->tipoValor == T_INTEIRO)
            fprintf(file, "call i32 (ptr, ...) @__isoc99_scanf(ptr @read_int, ptr %%tmp%d)\n", termo->tmp);
        else if(termo->simbolo->tipoValor == T_REAL)
            fprintf(file, "call i32 (ptr, ...) @__isoc99_scanf(ptr @read_float, ptr %%tmp%d)\n", termo->tmp);
    }
}

void addWrite(FILE *file, lista_termos_t *lista_termos, int *t_counter) {
    if(lista_termos == NULL)
        return;
    
    termo_t * termo = lista_termos->termo;

    if(PRINT == 1) printf("Adicionando write, termo %d\n", termo->tmp);

    if(termo->simbolo != NULL && termo->simbolo->escopo > 0) {
        termo = load_valor(file, termo, termo->simbolo->escopo, t_counter);
    }

    if(termo->simbolo && termo->simbolo->escopo == 0) {
        if(termo->simbolo->tipoValor == T_INTEIRO)
            fprintf(file, "call i32 (ptr, ...) @printf(ptr @write_int, i32 %%tmp%d)\n", termo->tmp);
        else if(termo->simbolo->tipoValor == T_REAL)
            fprintf(file, "call i32 (ptr, ...) @printf(ptr  @write_float, double %%tmp%d)\n", termo->tmp);
    } else {
        if(termo->tipoValor == T_INTEIRO) {
            fprintf(file, "call i32 (ptr, ...) @printf(ptr @write_int, i32 ");
            if(termo->string == NULL) {
                fprintf(file, "%%tmp%d)\n", termo->tmp);
            } else {
                fprintf(file, "%s)\n", termo->string);
            }
        } else if(termo->tipoValor == T_REAL) {
            fprintf(file, "call i32 (ptr, ...) @printf(ptr  @write_float, double ");
            if(termo->string == NULL) {
                fprintf(file, "%%tmp%d)\n", termo->tmp);
            } else {
                fprintf(file, "%s)\n", termo->string);
            }
        }
    }
}

void addVar(FILE *file, lista_simbolos_t *lista, int escopo) {
    if(PRINT == 1) printf("Adicionando variáveis... \n");
    lista_simbolos_t * aux = lista;
    if(escopo > 0) {
        while(aux) {
            if(aux->simbolo->tipoValor == T_INTEIRO) {
                fprintf(file, "%%%s = alloca i32\n", aux->simbolo->nome);
            } else if(aux->simbolo->tipoValor == T_REAL) {
                fprintf(file, "%%%s = alloca double\n", aux->simbolo->nome);
            }
            aux = aux->proximo;
        }
    } else {
        while(aux) {
            if(aux->simbolo->tipoValor == T_INTEIRO) {
                fprintf(file, "@%s = global i32 0\n", aux->simbolo->nome);
            } else if(aux->simbolo->tipoValor == T_REAL) {
                fprintf(file, "@%s = global double 0.0\n", aux->simbolo->nome);
            }
            aux = aux->proximo;
        }
    }

    fprintf(file, "\n", NULL);

}

void addAllocaRetornoFuncao(FILE *file, simbolo_t *simbolo) {
    if(PRINT == 1) printf("Adicionando alloca para retorno de funcao... \n");
    if(simbolo->tipoValor == T_INTEIRO) {
        fprintf(file, "%%retvar = alloca i32\n");
    } else if(simbolo->tipoValor == T_REAL) {
        fprintf(file, "%%retvar = alloca double\n");
    }
}

void addFuncao(FILE *file, simbolo_t *simbolo, simbolo_t **tabela){
    if(PRINT == 1) printf("Adicionando funcao... \n");
    if(simbolo->tipoValor == T_INTEIRO) {
        fprintf(file, "define i32 @%s (", simbolo->nome);
    } else if (simbolo->tipoValor == T_REAL) {
        fprintf(file, "define double @%s (", simbolo->nome);
    } else {
        fprintf(file, "define void @%s (", simbolo->nome);
    }

    addFuncaoArgs(file, simbolo);

    fprintf(file, " {\n", NULL);
    fprintf(file, "entry:\n", NULL);
    if(simbolo->tipoSimbolo != T_PROCEDIMENTO)
        addAllocaRetornoFuncao(file, simbolo);
}

void addFuncaoArgs(FILE *file, simbolo_t *simbolo){
    if(PRINT == 1) printf("Adicionando funcao... \n");
    lista_args_t* aux = simbolo->lista_argumentos;
    while(aux) {
        if(aux->tipoVariavel == V_VAR) {
            fprintf(file, "ptr %%%s", aux->nome);
        } else if(aux->tipoValor == T_INTEIRO) {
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

termo_t *addChamadaFuncao(FILE *file, simbolo_t **tabela, simbolo_t *simbolo, lista_termos_t *lista_termos, int *t_counter, int yylineno) {
    if(PRINT == 1) printf("Adicionando chamada de funcao\n");

    verifica_num_args(lista_termos, simbolo, file, yylineno);
    verifica_tipo_args(lista_termos, simbolo, file, yylineno);

    termo_t *expressao = malloc(sizeof(termo_t));
    expressao->tmp = (*t_counter)++;
    expressao->tipoValor = simbolo->tipoValor;
    if(simbolo->tipoSimbolo != T_PROCEDIMENTO)
        fprintf(file, "%%tmp%d = ", expressao->tmp);

    if(simbolo->tipoValor == T_INTEIRO) {
        fprintf(file, "call i32 @%s(", simbolo->nome);
    } else if(simbolo->tipoValor == T_REAL) {
        fprintf(file, "call double @%s(", simbolo->nome);
    } else {
        fprintf(file, "call void @%s(", simbolo->nome);
    }

    
    if(lista_termos != NULL && lista_termos->termo != NULL) {
        lista_termos_t *aux = lista_termos;
        lista_args_t *aux_args = simbolo->lista_argumentos;
        while(aux) {
            if(PRINT == 1) printf("entrou no while da lista de termos\n");
            termo_t *termo = aux->termo;
            if(PRINT == 1) printf("\n");
            if(aux_args->tipoVariavel == V_VAR) {
                if(termo->simbolo != NULL && termo->simbolo->escopo == 0) {
                    fprintf(file, "ptr @%s", termo->simbolo->nome);
                } else if(termo->simbolo != NULL) {
                    fprintf(file, "ptr %%%s", termo->simbolo->nome);
                }
            } else if(termo->tipoValor == T_INTEIRO) {
                if (termo->string == NULL) {
                    fprintf(file, "i32 %%tmp%d", termo->tmp);
                }else if(termo->simbolo != NULL) {
                    fprintf(file, "i32 %%%s", termo->simbolo->nome);
                } else {
                    fprintf(file, "i32 %s", termo->string);
                }
            } else if(termo->tipoValor == T_REAL) {
                if(termo->string == NULL) {
                    fprintf(file, "double %%tmp%d", termo->tmp);
                } else if (termo->simbolo != NULL) {
                    fprintf(file, "double %%%s", termo->simbolo->nome);
                } else {
                    fprintf(file, "double %s", termo->string);
                }
            }

            aux =  aux->proximo;
            aux_args = aux_args->proximo;
            if(aux)
                fprintf(file, ", ");
            else
                fprintf(file, ")\n");
        }
    } else {
        fprintf(file, ")\n");
    }
    return expressao;
}

void store_local(FILE *file, termo_t *expressao, simbolo_t **tabela, simbolo_t *variavel, int escopo) {
    if(PRINT == 1) printf("store_local\n");
    espaco(file, escopo);
    if(expressao->simbolo != NULL && expressao->simbolo->tipoSimbolo == T_VARIAVEL && expressao->simbolo->tipoVariavel == V_PARAMETRO && expressao->simbolo->alterado == 0) {
        if (expressao->tipoValor == T_INTEIRO) {
            fprintf(file, "store i32 %%%s, i32* %%%s\n", expressao->simbolo->nome, variavel->nome);
        } else if (expressao->tipoValor == T_REAL) {
            fprintf(file, "store double %%%s, double* %%%s\n", expressao->simbolo->nome, variavel->nome);
        }
    } else if (expressao->string == NULL) {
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

void store_global(FILE *file, termo_t *expressao, simbolo_t **tabela, simbolo_t *variavel, int escopo) {
    if(PRINT == 1) printf("store_global\n");
    espaco(file, escopo);
    if (expressao->string == NULL) {
        if (expressao->tipoValor == T_INTEIRO) {
            fprintf(file, "store i32 %%tmp%d, i32* @%s\n", expressao->tmp, variavel->nome);
        } else if (expressao->tipoValor == T_REAL) {
            fprintf(file, "store double %%tmp%d, double* @%s\n", expressao->tmp, variavel->nome);
        }
    } else {
        if (expressao->tipoValor == T_INTEIRO) {
            fprintf(file, "store i32 %s, i32* @%s\n", expressao->string, variavel->nome);
        } else if (expressao->tipoValor == T_REAL) {
            fprintf(file, "store double %s, double* @%s\n", expressao->string, variavel->nome);
        }
    }
}

void store(FILE *file, termo_t *expressao, simbolo_t **tabela, simbolo_t *variavel, int escopo, int yylineno) {
    if(PRINT == 1) printf("Adicionando atribuição\n");

    if(expressao == NULL) {
        if(PRINT == 1) printf("-- Expressao nula na atribuicao\n");
        return;
    }

    if (expressao->tipoValor == T_INTEIRO || expressao->tipoValor == T_REAL) 
        verifica_tipo_atribuicao(file, expressao->tipoValor, variavel->tipoValor, variavel, yylineno);

    if(variavel->escopo == 0)
        store_global(file, expressao, tabela, variavel, escopo);
    else
        store_local(file, expressao, tabela, variavel, escopo);

    variavel->stored = 1;
    expressao->simbolo = variavel;
}

termo_t *operacao_numerica(FILE *file, termo_t *termo1, termo_t *termo2, int escopo, int *t_counter, TipoOperacao tipoOperacao, int yylineno) {    
    if(PRINT == 1) printf("Adicionando operação de soma\n");

    if(termo1 == NULL) {
        termo1 = malloc(sizeof(termo_t));
        termo1->tipoValor = T_INTEIRO;
        termo1->string = strdup("0");
        termo1->tipoExpressao = E_NUMERICA;
    }
    if(termo2 == NULL) {
        termo2 = malloc(sizeof(termo_t));
        termo2->tipoValor = T_INTEIRO;
        termo2->string = strdup("0");
        termo2->tipoExpressao = E_NUMERICA;
    }

    int operacaoReal = termo1->tipoValor == T_REAL || termo2->tipoValor == T_REAL;


    // Se for variável global, precisa carregar o valor primeiro
    if(termo1->simbolo != NULL && termo1->simbolo->tipoSimbolo == T_VARIAVEL && termo1->simbolo->tipoVariavel != V_PARAMETRO) {
        termo1 = load_valor(file, termo1, escopo, t_counter);
    }
    if(termo2->simbolo != NULL && termo2->simbolo->tipoSimbolo == T_VARIAVEL && termo2->simbolo->tipoVariavel != V_PARAMETRO) {
        termo2 = load_valor(file, termo2, escopo, t_counter);
    }

    verifica_tipo_op_num(file, termo1->tipoValor, termo2->tipoValor, yylineno);

    if(tipoOperacao == OP_DIVISAO || tipoOperacao == OP_DIV || tipoOperacao == OP_MOD) {
        if(tipoOperacao == OP_MOD || tipoOperacao == OP_DIV) {
            // Mod e Div sempre operam com inteiros
            verifica_mod_div(file, termo1->tipoValor, termo2->tipoValor, yylineno);
            operacaoReal = 0;
        }
        if(tipoOperacao == OP_DIVISAO) {
            // Divisão sempre opera com reais
            if(termo1->tipoValor == T_INTEIRO)
                termo1 = convert_int_to_real(file, termo1, escopo, t_counter);
            if(termo2->tipoValor == T_INTEIRO)
                termo2 = convert_int_to_real(file, termo2, escopo, t_counter);
            verifica_divisao_real(file, termo1->tipoValor, termo2->tipoValor, yylineno);
            operacaoReal = 1;
        }
    }
    else {
        // Converte inteiros para reais se necessário
        if(termo1->tipoValor == T_INTEIRO && operacaoReal) {
            termo1 = convert_int_to_real(file, termo1, escopo, t_counter);
        }
        if(termo2->tipoValor == T_INTEIRO && operacaoReal) {
            termo2 = convert_int_to_real(file, termo2, escopo, t_counter);
        }
    }

    // Cria o termo resultado
    termo_t *resultado = malloc(sizeof(termo_t));
    resultado->tmp = (*t_counter)++;
    resultado->tipoExpressao = E_NUMERICA;
    if(operacaoReal) {
        espaco(file, escopo);
        if(tipoOperacao == OP_SOMA)
            fprintf(file, "%%tmp%d = fadd double ", resultado->tmp);
        else if(tipoOperacao == OP_SUBTRACAO)
            fprintf(file, "%%tmp%d = fsub double ", resultado->tmp);
        else if(tipoOperacao == OP_MULTIPLICACAO)
            fprintf(file, "%%tmp%d = fmul double ", resultado->tmp);
        else if(tipoOperacao == OP_DIVISAO)
            fprintf(file, "%%tmp%d = fdiv double ", resultado->tmp);
        else if(tipoOperacao == OP_MOD)
            fprintf(file, "%%tmp%d = frem double ", resultado->tmp);
        else if(tipoOperacao == OP_DIV)
            fprintf(file, "%%tmp%d = fdiv double ", resultado->tmp);
        resultado->tipoValor = T_REAL;
    } else {
        espaco(file, escopo);
        if(tipoOperacao == OP_SOMA)
            fprintf(file, "%%tmp%d = add i32 ", resultado->tmp);
        else if(tipoOperacao == OP_SUBTRACAO)
            fprintf(file, "%%tmp%d = sub i32 ", resultado->tmp);
        else if(tipoOperacao == OP_MULTIPLICACAO)
            fprintf(file, "%%tmp%d = mul i32 ", resultado->tmp);
        else if(tipoOperacao == OP_DIVISAO)
            fprintf(file, "%%tmp%d = sdiv i32 ", resultado->tmp);
        else if(tipoOperacao == OP_MOD)
            fprintf(file, "%%tmp%d = srem i32 ", resultado->tmp);
        else if(tipoOperacao == OP_DIV)
            fprintf(file, "%%tmp%d = sdiv i32 ", resultado->tmp);
        resultado->tipoValor = T_INTEIRO;
    }


    // Adiciona os operandos
    imprimeTermoOperacao(file, termo1, 1, t_counter);
    imprimeTermoOperacao(file, termo2, 2, t_counter);
    fprintf(file, "\n\n", NULL);
    if(PRINT == 1) printf("Resultado da soma está em %%tmp%d\n", resultado->tmp);
    resultado->stored = 1;
    return resultado;
}

termo_t *operacao_relacional(FILE *file, termo_t *termo1, termo_t *termo2, int escopo, int *t_counter, TipoOperacao tipoOperacao, int yylineno) {
    
    if(PRINT == 1) printf("Adicionando operação relacional\n");
    int operacaoReal = termo1->tipoValor == T_REAL || termo2->tipoValor == T_REAL;

    if(termo1->simbolo != NULL && termo1->simbolo->tipoSimbolo == T_VARIAVEL && termo1->simbolo->tipoVariavel != V_PARAMETRO) {
        termo1 = load_valor(file, termo1, escopo, t_counter);
    }
    if(termo2->simbolo != NULL && termo2->simbolo->tipoSimbolo == T_VARIAVEL && termo2->simbolo->tipoVariavel != V_PARAMETRO) {
        termo2 = load_valor(file, termo2, escopo, t_counter);
    }

    verifica_tipo_op_rel(file, termo1->tipoValor, termo2->tipoValor, yylineno);
    if(operacaoReal) {
        // Converte para double
        if(termo1->tipoValor == T_INTEIRO)
            termo1 = convert_int_to_real(file, termo1, escopo, t_counter);
        if(termo2->tipoValor == T_INTEIRO)
            termo2 = convert_int_to_real(file, termo2, escopo, t_counter);
    } else {
        // Converte para inteiro
        if(termo1->tipoValor == T_REAL)
            termo1 = convert_real_to_int(file, termo1, escopo, t_counter);
        if(termo2->tipoValor == T_REAL)
            termo2 = convert_real_to_int(file, termo2, escopo, t_counter);
    }

    // Cria o termo resultado
    termo_t *resultado = malloc(sizeof(termo_t));
    resultado->tmp = (*t_counter)++;
    resultado->tipoExpressao = E_RELACIONAL;
    espaco(file, escopo);
    if(operacaoReal) {
        if(tipoOperacao == OP_IGUAL)
            fprintf(file, "%%tmp%d = fcmp oeq double ", resultado->tmp);
        else if(tipoOperacao == OP_DIFERENTE)
            fprintf(file, "%%tmp%d = fcmp one double ", resultado->tmp);
        else if(tipoOperacao == OP_MENOR)
            fprintf(file, "%%tmp%d = fcmp olt double ", resultado->tmp);
        else if(tipoOperacao == OP_MENOR_IGUAL)
            fprintf(file, "%%tmp%d = fcmp ole double ", resultado->tmp);
        else if(tipoOperacao == OP_MAIOR)
            fprintf(file, "%%tmp%d = fcmp ogt double ", resultado->tmp);
        else if(tipoOperacao == OP_MAIOR_IGUAL)
            fprintf(file, "%%tmp%d = fcmp oge double ", resultado->tmp);
    } else {
        if(tipoOperacao == OP_IGUAL)
            fprintf(file, "%%tmp%d = icmp eq i32 ", resultado->tmp);
        else if(tipoOperacao == OP_DIFERENTE)
            fprintf(file, "%%tmp%d = icmp ne i32 ", resultado->tmp);
        else if(tipoOperacao == OP_MENOR)
            fprintf(file, "%%tmp%d = icmp slt i32 ", resultado->tmp);
        else if(tipoOperacao == OP_MENOR_IGUAL)
            fprintf(file, "%%tmp%d = icmp sle i32 ", resultado->tmp);
        else if(tipoOperacao == OP_MAIOR)
            fprintf(file, "%%tmp%d = icmp sgt i32 ", resultado->tmp);
        else if(tipoOperacao == OP_MAIOR_IGUAL)
            fprintf(file, "%%tmp%d = icmp sge i32 ", resultado->tmp);
    }

    // Adiciona os operandos
    imprimeTermoOperacao(file, termo1, 1, t_counter);
    imprimeTermoOperacao(file, termo2, 2, t_counter);

    fprintf(file, "\n\n", NULL);
    if(PRINT == 1) printf("Resultado da operação booleana está em %%tmp%d\n", resultado->tmp);
    resultado->stored = 1;
    return resultado;
}

void fimFuncao(FILE *file, simbolo_t *simbolo, int escopo) {
    espaco(file, escopo);
    if(simbolo->tipoSimbolo != T_PROCEDIMENTO) {
        if(simbolo->tipoValor == T_INTEIRO)
            fprintf(file, "%%result = load i32, ptr %%retvar\n");
        else if(simbolo->tipoValor == T_REAL)
            fprintf(file, "%%result = load double, ptr %%retvar\n");

        fprintf(file, "ret i32 %%result\n");
    } else {
        fprintf(file, "ret void\n");
    }
    fprintf(file, "\n}\n", NULL);
}

termo_t *load_valor(FILE *file, termo_t *termo, int escopo, int *t_counter) {
    if(PRINT == 1) printf("Adicionando load de valor\n");
        
    if(termo->simbolo == NULL || termo->simbolo->tipoSimbolo == T_FUNCAO) {
        return termo;
    }
    
    termo_t *novo_termo = malloc(sizeof(termo_t));
    novo_termo->tipoValor = termo->tipoValor;
    novo_termo->tmp = (*t_counter)++;
    novo_termo->simbolo = termo->simbolo;
    termo->simbolo->termo = novo_termo;


    espaco(file, escopo);

    if (termo->simbolo->tipoVariavel != V_PARAMETRO) {
        if(termo->simbolo->escopo > 0) {
            if (termo->tipoValor == T_INTEIRO) {
                fprintf(file, "%%tmp%d = load i32, i32* %%%s\n", novo_termo->tmp, termo->simbolo->nome);
            } else if (termo->tipoValor == T_REAL) {
                fprintf(file, "%%tmp%d = load double, double* %%%s\n", novo_termo->tmp, termo->simbolo->nome);
            }
        } else {
            if (termo->tipoValor == T_INTEIRO) {
                fprintf(file, "%%tmp%d = load i32, i32* @%s\n", novo_termo->tmp, termo->simbolo->nome);
            } else if (termo->tipoValor == T_REAL) {
                fprintf(file, "%%tmp%d = load double, double* @%s\n", novo_termo->tmp, termo->simbolo->nome);
            }
        }
    }

    return novo_termo;
}

void atualiza_valor_tabela(simbolo_t **tabela, simbolo_t *variavel, termo_t *expressao) {
    if(variavel == NULL || expressao == NULL) {
        if(PRINT == 1) printf("Variavel ou expressao nula na atualizacao da tabela\n");
        return;
    }
    if(PRINT == 1) printf("Atualizando valor da tabela para %s\n", variavel->nome);

    simbolo_t *funcao = buscar_simbolo(variavel->nome, tabela, variavel->escopo-1);
    char buffer[64];
    sprintf(buffer, "%%tmp%d", expressao->tmp);
    if(funcao != NULL) {
        if(PRINT == 1) printf("Atualizando valor de retorno da funcao %s\n", funcao->nome);
        funcao->valor = strdup(buffer);
        funcao->termo = expressao;

        variavel->termo = expressao;
        variavel->valor = strdup(buffer);
    } else {
        if(PRINT == 1) printf("Atualizando valor da variavel %s  com o valor %s\n", variavel->nome, buffer);
        variavel->valor = strdup(buffer);
        variavel->termo = expressao;
    }
}

termo_t *convert_int_to_real(FILE *file, termo_t *termo_int, int escopo, int *t_counter) {
    if(PRINT == 1) printf("Convertendo inteiro para real\n");

    termo_t *termo_real = malloc(sizeof(termo_t));
    termo_real->tipoValor = T_REAL;
    termo_real->tmp = (*t_counter)++;

    // Se for variável global, precisa carregar o valor primeiro
    if(termo_int->simbolo != NULL && termo_int->simbolo->escopo == 0) {
        termo_int = load_valor(file, termo_int, escopo, t_counter);
    }

    espaco(file, escopo);
    fprintf(file, "%%tmp%d = sitofp i32 ", termo_real->tmp);

    if (termo_int->simbolo != NULL && termo_int->simbolo->tipoVariavel == V_PARAMETRO) {
        if(termo_int->simbolo->valor != NULL) {
            fprintf(file, "%s to double\n", termo_int->simbolo->valor);
        } else {
            fprintf(file, "%%%s to double\n", termo_int->simbolo->nome);
        }
    } else if (termo_int->string == NULL) {
        fprintf(file, "%%tmp%d to double\n", termo_int->tmp);
    } else {
        fprintf(file, "%s to double\n", termo_int->string);
    }

    return termo_real;
}

termo_t *convert_real_to_int(FILE *file, termo_t *termo_double, int escopo, int *t_counter) {
    if(PRINT == 1) printf("Convertendo real para inteiro\n");

    termo_t *termo_int = malloc(sizeof(termo_t));
    termo_int->tipoValor = T_INTEIRO;
    termo_int->tmp = (*t_counter)++;

    // Se for variável global, precisa carregar o valor primeiro
    if(termo_double->simbolo != NULL && termo_double->simbolo->escopo == 0) {
        termo_double = load_valor(file, termo_double, escopo, t_counter);
    }

    espaco(file, escopo);
    fprintf(file, "%%tmp%d = fptosi double ", termo_int->tmp);

    if (termo_double->simbolo != NULL) {
        if(termo_double->simbolo->valor != NULL) {
            fprintf(file, "%s to i32\n", termo_double->simbolo->valor);
        } else {
            fprintf(file, "%%%s to i32\n", termo_double->simbolo->nome);
        }
    } else if (termo_double->string == NULL) {
        fprintf(file, "%%tmp%d to i32\n", termo_double->tmp);
    } else {
        fprintf(file, "%s to i32\n", termo_double->string);
    }

    return termo_int;
}

void addMain(FILE *file) {
    if(PRINT == 1) printf("------------ ENTROU NA MAIN ------------ \n");
    fprintf(file, "define i32 @main() {\n", NULL);
    fprintf(file, "entry:\n");
}

void addBloco(FILE *file, int b_counter, TipoBloco tipoBloco) {
    if(PRINT == 1) printf("Adiciona bloco\n");
    if(tipoBloco == B_THEN)
        fprintf(file, "then%d:\n", b_counter);
    else if(tipoBloco == B_ELSE)
        fprintf(file, "else%d:\n", b_counter);
    else if(tipoBloco == B_END)
        fprintf(file, "end%d:\n", b_counter);
    else if(tipoBloco == B_WHILE_COND)
        fprintf(file, "w_cond%d:\n", b_counter);
    else if(tipoBloco == B_WHILE_CORPO)
        fprintf(file, "w_corpo%d:\n", b_counter);

}

void addEnd(FILE *file) {
    fprintf(file, "ret i32 0\n", NULL);
    fprintf(file, "}\n", NULL);
}

void addBranchLabel(FILE *file, int b_counter, TipoBranch tipoBranch) {
    if(tipoBranch == BRANCH_END)
        fprintf(file, "br label %%end%d\n", b_counter);
    else if(tipoBranch == BRANCH_COND)
        fprintf(file, "br label %%w_cond%d\n", b_counter);
}

void addBranchIfElse(FILE *file, termo_t *termo, int b_counter) {
    fprintf(file, "br i1 %%tmp%d, label %%then%d, label %%else%d\n", termo->tmp, b_counter, b_counter);
}

void addBranchWhile(FILE *file, termo_t *termo, int b_counter) {
    fprintf(file, "br i1 %%tmp%d, label %%w_corpo%d, label %%end%d\n", termo->tmp, b_counter, b_counter);
}

void addArgumentoFuncao(FILE *file, termo_t *termo) {
    if(termo->tipoValor == T_INTEIRO) {
        if(termo->string != NULL)
            fprintf(file, "i32 %s", termo->string);
        else
            fprintf(file, "i32 %%tmp%d", termo->tmp);
    } else if(termo->tipoValor == T_REAL) {
        fprintf(file, "double %%tmp%d", termo->tmp);
    }
}

termo_t *addAtribuicaoFuncao(FILE *file, simbolo_t *simbolo, int *t_counter) {
    if(PRINT == 1) printf("Adicionando atribuicao de funcao\n");
    espaco(file, simbolo->escopo);
    termo_t *expressao = malloc(sizeof(termo_t));
    expressao->tmp = (*t_counter)++;
    expressao->tipoValor = simbolo->tipoValor;
    fprintf(file, "%%tmp%d = ", expressao->tmp);
    return expressao;
}

void addRetornoFuncao(FILE *file, termo_t *termo, simbolo_t *simbolo, int escopo, int *t_counter, int yylineno) {
    if(PRINT == 1) printf("Adicionando retorno de funcao\n");
    
    if(termo == NULL) {
        if(PRINT == 1) printf("-- Termo nulo no retorno da funcao\n");
        return;
    }

    if(termo->simbolo != NULL && termo->simbolo->tipoVariavel != V_PARAMETRO) {
        termo = load_valor(file, termo, termo->simbolo->escopo, t_counter);
    }

    if(simbolo->tipoValor == T_INTEIRO)
        fprintf(file, "store i32 ");
    else if(simbolo->tipoValor == T_REAL)
        fprintf(file, "store double ");
    
    imprimeTermoOperacao(file, termo, 1, t_counter);
    fprintf(file, " ptr %%retvar\n");

}

// ----------- AUXILIARES -----------

void espaco(FILE *file, int escopo) {
    for (int i=0; i<escopo; i++) {
        fprintf(file, "    ", NULL);
    }
}

void imprimeTermoOperacao(FILE *file, termo_t *termo, int pos, int *t_counter) {
    if(PRINT == 1) printf("Imprimindo termo na operacao\n");

    if (pos == 1) {
        if(termo->simbolo != NULL && termo->simbolo->tipoVariavel == V_PARAMETRO && termo->simbolo->alterado == 0) {
            fprintf(file, "%%%s,", termo->simbolo->nome);
        } else if (termo->string == NULL) {
            fprintf(file, "%%tmp%d, ", termo->tmp);
        } else if(termo->string != NULL) {
            fprintf(file, "%s, ", termo->string);
        }
    } else if(pos == 2) {
        if(termo->simbolo != NULL && termo->simbolo->tipoVariavel == V_PARAMETRO && termo->simbolo->alterado == 0) {
            fprintf(file, "%%%s", termo->simbolo->nome);
        } else if (termo->string == NULL) {
            fprintf(file, "%%tmp%d", termo->tmp);
        } else if(termo->string != NULL) {
            fprintf(file, "%s", termo->string);
        }
    }
}