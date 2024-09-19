//criando biblioteca
#ifndef __JOGO__   //verifica se modulo jah foi definido
#define __JOGO__   //define nome de modulo

//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//struct
struct tipo_noh_duplo{

    int pontuacao;
    char id;
    struct tipo_noh_duplo *prox;
    struct tipo_noh_duplo *ant;

};
typedef struct tipo_noh_duplo Noh;

//struct
struct tipo_noh{

    int pontos;
    Noh *posicaoAtual;
    char nome[20];
    struct tipo_noh *prox;
    char direcao; //f para ir pra frente e a para ir para atras

};
typedef struct tipo_noh Noh_Jogador;

//prototipaçao de funções
void insere_casas(Noh**, char id, int valor);
void insere_jogador(Noh_Jogador**, char nome[20], Noh*);
void imprime_tabuleiro(Noh*);
void imprime_tabuleiro_circular(Noh *lista1, int T);
void imprime_lista_jogador(Noh_Jogador *lista1);
void criaTabuleiro(Noh **tabuleiro, int T);
void entrada_jogadores(Noh_Jogador **lista, int N, Noh*);
void faz_tabuleiro_circular(Noh **tabuleiro);
void faz_lista_circular(Noh_Jogador *tabuleiro);
int sorteiaDado();
void atualizaPosFrente(Noh_Jogador** jogador, int numJogada);
void atualizaPosAtras(Noh_Jogador** jogador, int numJogada);

#endif __JOGO__ 