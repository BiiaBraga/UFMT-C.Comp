//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//struct
struct str_noh{
    int valor;
    struct str_noh *prox;
};
typedef struct str_noh Noh;

//Prototipação de funções
void insere(Noh**, int valor);
int removeFila(Noh**);
void imprime(Noh*);


//--------------------------DESENVOLVIMENTO------------------------//

//função que insere valor
void insere(Noh **fila, int valor){
    Noh *novo_noh, *aux;

    //aloca memória para novo_noh
    novo_noh = (Noh*) malloc (sizeof(Noh));

    if (*fila == NULL){
        *fila = novo_noh;
        novo_noh->valor = valor;
        novo_noh->prox = NULL;
    } else {

        aux = *fila;
        while (aux->prox != NULL) {
            aux = aux->prox;
        }
        aux->prox = novo_noh;
        novo_noh->valor = valor;
        novo_noh->prox = NULL;
    }
}

//função que remove valor do começo
int removeFila(Noh **fila){
    
    int removido;
    int *aux;

    if (*fila == NULL){
        printf("[ERRO] A FILA ESTAH VAZIA!");
        return NULL;
        
    } else {
        aux = *fila;
        removido = (*fila)->valor;
        *fila = (*fila)->prox;
        free(aux);

        return removido;
    } 
}

//função que imprime
void imprime(Noh *fila){

    while (fila != NULL){
        printf("[%d] ", fila->valor);
        fila=fila->prox;
    }
    printf(" -> NULO \n");
}


//------------ TESTE PARA A ESTRUTURA -------------
int main(){
    Noh *minha_fila;

    minha_fila = NULL;

    insere(&minha_fila, 7);
    insere(&minha_fila, 1);
    insere(&minha_fila, 9);
    insere(&minha_fila, 5);
    insere(&minha_fila, 3);

    imprime(minha_fila);

    printf("valor removido da fila eh %d\n", removeFila(&minha_fila));
    printf("valor removido da fila eh %d\n", removeFila(&minha_fila));
    printf("valor removido da fila eh %d\n", removeFila(&minha_fila));

    imprime (minha_fila);  

}