//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//definicao de constante
#define N 10

//struct de lista
struct tipo_lista {
    int lista[N];
    int cont;
};
typedef struct tipo_lista Lista;

//prototipacao de funções
int verifica_vazia(Lista);
int verifica_cheio(Lista);
void insere_inicio(Lista*, int);
void insere_fim(Lista*, int);
void insere_pos(Lista*, int, int);
int remove_inicio(Lista*);
int remove_fim(Lista*);
int remove_pos(Lista*, int);
int remove_por_valor(Lista*, int);
int busca_valor(Lista, int); //retorna posicao
int busca_maior_valor(Lista);
int busca_menor_valor(Lista);
void imprime(Lista);

//Funções

int verifica_vazia(Lista lista1){

    if (lista1.cont == 0){
        return 1;
    } else {
        return 0;
    }
}


int verifica_cheia(Lista lista1){

    if (lista1.cont == N){
        return 1;
    } else {
        return 0;
    }
}


void insere_inicio(Lista *lista1, int valor){

    if (verifica_cheia(*lista1) == 1){
        printf("[ERRO] A LISTA ESTA CHEIA!");
        return 0;
    } else {
        for(){

        }
        lista1->lista[lista1->cont++] = valor;
    }
}


void insere_fim(Lista *lista1, int valor){
    if(verifica_cheia(*lista1) == 1){
        printf ("[ERRO] A LISTA ESTA CHEIA!");
        return 0;
    } else {

        lista1->lista[lista1->cont++] = valor;
    }
}


void insere_pos(Lista* lista1, int valor, int pos){
    if(verifica_cheia(*lista1) == 1){
        printf("[ERRO] A LISTA ESTA CHEIA");
        return 0;
    } else {
        //verifica se a posicao he valida
        if(pos > lista1->cont){

        }
        
        lista1->lista[pos] = valor;
    }
}


int remove_inicio(Lista *lista1){
    if(verifica_vazia(*lista1) == 1) {
        printf("[ERRO] A LISTA ESTA VAZIA");
        return 0;
    } else {

    }
}


int remove_fim(Lista *lista1){
    if(verifica_vazia(*lista1) == 1) {
        printf("[ERRO] A LISTA ESTA VAZIA");
        return 0;
    } else {

    }

}


int remove_pos(Lista *lista1, int pos){
    if(verifica_vazia(*lista1) == 1) {
        printf("[ERRO] A LISTA ESTA VAZIA");
        return 0;
    } else {

    }
}

int remove_por_valor(Lista *lista1, int valor){
    if(verifica_vazia(*lista1) == 1) {
        printf("[ERRO] A LISTA ESTA VAZIA");
        return 0;
    } else {
        int pos = busca_valor(*lista1, valor);
        if(pos == -1){
            return 0;
        } else {
            
        }
        
    }
}

int busca_valor(Lista lista1, int valor);{ //retorna posicao
    int pos;
    for(pos = 0, pos < lista1.cont, pos++){
        if(valor == lista1.lista[pos]){
            return pos ;
        } 
    }

    return -1;
} 

int busca_maior_valor(Lista);
int busca_menor_valor(Lista);
void imprime(Lista);



