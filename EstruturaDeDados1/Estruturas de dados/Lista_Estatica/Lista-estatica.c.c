//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//constante
#define N 10

//struct de lista
struct tipo_lista {
    int cont;
    int lista [N];
};
typedef struct tipo_lista Lista;

//prototipação de funções
int verifica_vazia(Lista);
int verifica_cheia(Lista);
void insere_inicio(Lista*, int valor);
void insere_fim(Lista*, int valor);
void insere_pos(Lista*, int pos, int valor);
int remove_inicio(Lista*); //retorna o valor removido
int remove_fim(Lista*); //retorna o valor removido
int remove_pos(Lista*, int pos); //retorna o valor removido
int remove_por_valor(Lista*, int valor); //retorna o valor removido
int busca_valor(Lista, int valor); //retorna a posição
int busca_maior_valor(Lista); //retorna a posição
int busca_menor_valor(Lista); //retorna a posição
void imprime(Lista);

//DESENVOLVIMENTO DAS FUNÇÕES

//função que verifica se a lista está vazia ------------------------------------------------------------
int verifica_vazia(Lista lista1){
    if (lista1.cont == 0){
        return 1;
    } else {
        return 0;
    }
}

//função que verifica se a lista está cheia -----------------------------------------------------------
int verifica_cheia(Lista lista1){
    if (lista1.cont == N){
        return 1;
    } else {
        return 0;
    }
}

//função que insere valor no começo da lista
void insere_inicio(Lista *lista1, int valor){
    if (verifica_cheia(*lista1) == 1){
        printf("[ERRO] A LISTA ESTAH CHEIA!\n");
    } else {
        int i;
        for(i = 0; i < lista1->cont; i++){
            lista1->lista[lista1->cont] = lista1->lista[lista1->cont -1];
        }
        lista1->lista[lista1->cont] = valor;
    }
}

//função que insere no fim
void insere_fim(Lista*, int valor);

//função que insere em qualquer posição
void insere_pos(Lista*, int pos, int valor);

//função que remove do inicio ----------------------------------------------------------------------
int remove_inicio(Lista *lista1){ //retorna o valor removido
    if(verifica_vazia(*lista1) == 1){
        printf("[ERRO] A LISTA JAH ESTAH VAZIA!\n");
    } else {
        int i;
        int removido = lista1->lista[0];

        for(i = 0; i < lista1->cont; i++){
            lista1->lista[i] = lista1->lista[i+1];
        }

        lista1->cont = lista1->cont - 1;

        return removido;
    }
}

//função que remove do fim --------------------------------------------------------------------------
int remove_fim(Lista *lista1){ //retorna o valor removido
    if(verifica_vazia(*lista1) == 1){
        printf("[ERRO] A LISTA JA ESTAH VAZIA!\n");
    } else {
        lista1->cont = lista1->cont - 1;
    }
}

//função que remove em qualquer posição
int remove_pos(Lista *lista1, int pos){ //retorna o valor removido
    return
} 

//remove valor especifico ----------------------------------------------------------------------------
int remove_por_valor(Lista *lista1, int valor){ //retorna o valor removido
    int pos = busca_valor(*lista1, valor);
    int removido = remove_pos(*lista1, pos);

    return removido;
}

//busca o valor ---------------------------------------------------------------------------------------
int busca_valor(Lista lista1, int valor){ //retorna a posição
    int pos;
    for(pos = 0; pos < lista1.cont; pos++){
        if(lista1.lista[pos] == valor){
            return pos;
        } else {
            return -1;
        }
    }
}

//busca o maior valor---------------------------------------------------------------------------------
int busca_maior_valor(Lista lista1){ //retorna a posição
    int maior = lista1.lista[0];
    int i;
    for (i=1; i < lista1.cont; i++){
        if (lista1.lista[i] > lista1.lista[i]){
            maior  = lista1.lista[i];
        }
    }

    return maior;

}

//busca o menor valor
int busca_menor_valor(Lista); //retorna a posição

//imprime a Lista
void imprime(Lista);




