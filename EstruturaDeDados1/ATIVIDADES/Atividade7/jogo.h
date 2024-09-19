//define biblioteca
#ifndef ARV_BIN_C
#define ARV_BIN_C

//bibliotecas
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

//struct da arvore
struct tipo_noh{
    int dado;
    struct tipo_noh *esq;
    struct tipo_noh *dir;
};
typedef struct tipo_noh Noh;

//struct do jogador
struct tipo_jogador{
    int pontos;
    Noh *posicao;
    int status; //0 para perdedor e 1 se continua no jogo
};
typedef struct tipo_jogador Jogador;

//prototipação
void insereArvBin(Noh**, int);
int geraNumAleatorio();
void imprime(Noh*);
void iniciaJogadores(Jogador*, Jogador*, Noh*);
void jogada(Noh*, Jogador*);
void avaliaPontos(Jogador*, Jogador*);
int menuInicial();

#endif