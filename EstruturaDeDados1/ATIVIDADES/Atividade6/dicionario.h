//criando biblioteca
#ifndef __DICIONARIO__   //verifica se modulo jah foi definido
#define __DICIONARIO__   //define nome de modulo

//contantes
#define MAX_WORD 46
#define MAX_DEF 300 

//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//structs
struct Noh{
    struct Noh *prox;
    char palavra[MAX_WORD];
    char definicao[MAX_DEF];
};
typedef struct Noh Dado;

struct tipo_tabHash{
    Dado **tabela;
    int capacidade;

};
typedef struct tipo_tabHash Dicionario;

//prototipação
void InicializaDicionario(Dicionario*, int);
int funcHash(Dicionario, char palavra[MAX_WORD]);
void inserePalavra(Dicionario*, char palavra[MAX_WORD], char definicao[MAX_DEF]);
Dado *buscaTabHash(Dicionario, char palavra[MAX_WORD]);
void imprimeTabHash(Dicionario);
int menuInicial();

#endif  //__DICIONARIO__ 