# mingw32-make
# ./conclusao

all: conclusao

conclusao: principal.o implementacao.o
	g++ -o conclusao principal.o implementacao.o

principal.o: principal.cpp 
	g++ -c principal.cpp 

implementacao.o: implementacao.cpp 
	g++ -c implementacao.cpp 


clean:
	rm -rf *.o *~ conclusao