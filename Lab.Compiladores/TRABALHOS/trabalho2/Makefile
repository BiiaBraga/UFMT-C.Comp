all:gramatica.tab.o lex.yy.o
	gcc gramatica.tab.o lex.yy.o -o compilador

gramatica.tab.o: gramatica.tab.c
	gcc gramatica.tab.c -c

lex.yy.o: lex.yy.c
	gcc lex.yy.c -c

gramatica.tab.c: gramatica.y
	bison gramatica.y -d

lex.yy.c: lexico.l
	flex lexico.l

clean:
	rm *.o compilador gramatica.tab.c gramatica.tab.h lex.yy.c