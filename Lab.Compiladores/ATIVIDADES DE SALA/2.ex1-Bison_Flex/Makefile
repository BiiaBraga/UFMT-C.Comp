all:ex1.tab.o lex.yy.o
	gcc ex1.tab.o lex.yy.o -o compilador

ex1.tab.o: ex1.y
	gcc ex1.tab.c -c

lex.yy.o: ex1.l
	gcc lex.yy.c -c

ex1.y:
	bison ex1.y -d

ex1.l:
	flex ex1.l

clean:
	rm *.o compilador