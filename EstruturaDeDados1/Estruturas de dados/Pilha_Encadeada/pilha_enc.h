//criando biblioteca
#ifndef __PILHA_ENC__   //verifica se modulo jah foi definido
#define __PILHA_ENC__   //define nome de modulo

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


#endif __PILHA_ENC__ 