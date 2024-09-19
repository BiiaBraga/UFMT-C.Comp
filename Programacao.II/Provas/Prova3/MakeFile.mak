//MAKEFILE

CFLAGS = -o
CC = g++
Test: main.o implementacao.o
  $(CC) $(CFLAGS) -o Test main.o
implementacao.o main.o: main.cpp
  $(CC) $(CFLAGS) -c main.cpp
implementacao.o: implementacao.cpp
  $(CC) $(CFLAGS) -c implementacao.cpp
clean: rm -f core *.o