all:sintatico.tab.o lex.yy.o main.o codeGeneration.o
	gcc sintatico.tab.o lex.yy.o main.o codeGeneration.o -o compilador

sintatico.tab.o: sintatico.tab.c
	gcc sintatico.tab.c -c

lex.yy.o: lex.yy.c
	gcc lex.yy.c -c

sintatico.tab.c: sintatico.y
	bison sintatico.y -d

lex.yy.c: lexico.l
	flex lexico.l

main.o: main.c
	gcc main.c -c

codeGeneration.o: codeGeneration.c
	gcc codeGeneration.c -c

clean:
	rm *.o compilador sintatico.tab.c sintatico.tab.h lex.yy.c 

run:
	./compilador