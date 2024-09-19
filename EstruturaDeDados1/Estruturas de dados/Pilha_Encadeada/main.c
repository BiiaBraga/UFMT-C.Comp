//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include "pilha_enc.h"

//main
int main(){
    Noh *M_pilha;
    M_pilha = NULL;

    //chama função que empilha
    empilha(&M_pilha, 3);
    empilha(&M_pilha, 9);
    empilha(&M_pilha, 1);
    empilha(&M_pilha, 7);
    empilha(&M_pilha, 5);

    //chama função que imprime
    imprime(M_pilha);

    //chama função que imprime o topo
    printf("O topo da pilha eh: %d\n", topo(M_pilha));

    //chama função que desempilha
    printf("O valor desenpilhado eh: %d\n", desempilha(&M_pilha));
    printf("O valor desenpilhado eh: %d\n", desempilha(&M_pilha));
    printf("O valor desenpilhado eh: %d\n", desempilha(&M_pilha));
    printf("O valor desenpilhado eh: %d\n", desempilha(&M_pilha));
    printf("O valor desenpilhado eh: %d\n", desempilha(&M_pilha));

    //chama função que imprime
    imprime(M_pilha);

    //chama função que imprime o topo
    printf("O topo da pilha eh: %d\n", topo(M_pilha));

    return 1;

}