//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//struct
struct Pilha_enc {
    int valor;
    struct Pilha_enc *prox;
};
typedef struct Pilha_enc Noh;

//prototipação de funções
void empilha(Noh**, int valor);
int desempilha(Noh**);
int topo(Noh*);
void imprime(Noh*);

//IMPLEMENTAÇÃO--------------------------------------------

//função
void empilha(Noh **pilha1, int valor){
    Noh *novo_noh;

    if (*pilha1 == NULL){
        //aloca memória para novo noh
        novo_noh = (Noh*) malloc (sizeof (Noh));

        novo_noh->valor = valor;
        novo_noh->prox = NULL;
        *pilha1 = novo_noh;

    } else {
        //aloca memória para novo noh
        novo_noh = (Noh*) malloc (sizeof (Noh));

        novo_noh->prox = (*pilha1);
        
        *pilha1 = novo_noh;

        novo_noh->valor = valor;

    }
}

//função que retorna o valor desempilhado
int desempilha(Noh **pilha1){
    Noh *aux;
    int desempilhado;

    if(*pilha1 == NULL){ //verifica se fila estah vazia
        printf("[ERRO] A PILHA ESTAH VAZIA");
        return -1;

    } else {

        desempilhado = (*pilha1)->valor;
        aux = (*pilha1);
        (*pilha1) = (*pilha1)->prox;
        free(aux);

        return desempilhado;
    }
}


//função que retona o o valor do topo
int topo(Noh *pilha1){
    
    if(pilha1 == NULL){
        return NULL;

    } else {

        int topo;
        topo = pilha1->valor;

        return topo;
    }
}

//função que imprime a pilha
void imprime(Noh  *pilha1){
    printf("Pilha:");
    while (pilha1 != NULL){
        printf(" [%d] ", pilha1->valor);
        pilha1 = pilha1->prox;
    }
    
    printf(" ->NULO\n");
}

//MAIN----------------------------------------------------------------------------------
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