/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_COMPILADOR_TAB_H_INCLUDED
# define YY_YY_COMPILADOR_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    PROGRAM = 258,                 /* PROGRAM  */
    VAR = 259,                     /* VAR  */
    INTEIRO = 260,                 /* INTEIRO  */
    REAL = 261,                    /* REAL  */
    FUNCTION = 262,                /* FUNCTION  */
    PROCEDURE = 263,               /* PROCEDURE  */
    BEGIN_TOKEN = 264,             /* BEGIN_TOKEN  */
    END = 265,                     /* END  */
    IF = 266,                      /* IF  */
    THEN = 267,                    /* THEN  */
    ELSE = 268,                    /* ELSE  */
    DO = 269,                      /* DO  */
    OPERADOR_ATRIBUICAO = 270,     /* OPERADOR_ATRIBUICAO  */
    OR = 271,                      /* OR  */
    ABRE_PARENTESES = 272,         /* ABRE_PARENTESES  */
    FECHA_PARENTESES = 273,        /* FECHA_PARENTESES  */
    PONTO_FINAL = 274,             /* PONTO_FINAL  */
    PONTO_VIRGULA = 275,           /* PONTO_VIRGULA  */
    VIRGULA = 276,                 /* VIRGULA  */
    DOIS_PONTOS = 277,             /* DOIS_PONTOS  */
    ID = 278,                      /* ID  */
    INT_VAL = 279,                 /* INT_VAL  */
    REAL_VAL = 280,                /* REAL_VAL  */
    NUM = 281,                     /* NUM  */
    OPERADOR_MULTIPLICATIVO = 282, /* OPERADOR_MULTIPLICATIVO  */
    MAIS = 283,                    /* MAIS  */
    MENOS = 284,                   /* MENOS  */
    OPERADOR_RELACIONAL = 285,     /* OPERADOR_RELACIONAL  */
    WHILE = 286                    /* WHILE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 22 "compilador.y"

    int int_val;
    double real_val;
    char* str;
    TipoValor tipo_valor;
    lista_simbolos_t* lista_simbolos;
    lista_args_t *lista_argumentos;
    termo_t *termo;
    simbolo_t *simbolo;
    TipoOperacao tipo_operacao;
    bloco_t *bloco;
    lista_termos_t *lista_termos;

#line 109 "compilador.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_COMPILADOR_TAB_H_INCLUDED  */
