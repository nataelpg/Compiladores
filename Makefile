compilador: compilador.y compilador.l tabela_simbolos.c semantica.c tradutor.c
	bison -d compilador.y
	flex compilador.l
	clang -o compilador compilador.tab.c lex.yy.c tabela_simbolos.c semantica.c tradutor.c -lfl

clean:
	rm -f lex.yy.c compilador compilador.tab.c compilador.tab.h output.ll
