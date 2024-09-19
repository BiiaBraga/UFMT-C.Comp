//biblotecas
#include <stdio.h>
#include <stdlib.h>

//variaveis globais
int global;

//main
int main(){

    char *p = (char*) malloc(2);
    int x;
    printf("Código:%p\t\n Heap: %p\t\n Pilha: %p\t\n Dados Globais: %p\t\n", main, p, &x, &global);

    return 0;

}