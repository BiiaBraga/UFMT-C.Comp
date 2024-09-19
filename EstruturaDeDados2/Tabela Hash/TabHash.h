//criando biblioteca
#ifndef __TAB_HASH__   //verifica se modulo jah foi definido
#define __TAB_HASH__   //define nome de modulo

//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//struct
struct Noh{
    struct Noh *prox;
    int chave;
    int dado;
};
typedef struct Noh Dado;


//structs
struct tipo_tabHash{
    Dado **tabela;
    int capacidade;

};
typedef struct tipo_tabHash tabHash;

//prototipação
void InicializaTabHash(tabHash*, int);
int funcHash(tabHash, int);
void insereTabHash(tabHash*, int, int);
Dado *buscaTabHash(tabHash, int);
void imprimeTabHash(tabHash);

#endif __TAB_HASH__ 