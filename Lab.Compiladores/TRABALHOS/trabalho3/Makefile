all:tab_simb.tab.o lex.yy.o
	gcc tab_simb.tab.o lex.yy.o -o compilador

tab_simb.tab.o: tab_simb.tab.c
	gcc tab_simb.tab.c -c

lex.yy.o: lex.yy.c
	gcc lex.yy.c -c

tab_simb.tab.c: tab_simb.y
	bison tab_simb.y -d

lex.yy.c: tab_simb.l
	flex tab_simb.l

clean:
	rm *.o compilador tab_simb.tab.c tab_simb.tab.h lex.yy.c

run:
	./compilador