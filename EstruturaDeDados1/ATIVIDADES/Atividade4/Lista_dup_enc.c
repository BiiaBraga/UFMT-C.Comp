//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//struct
struct tipo_noh{

    int valor;
    struct tipo_noh *prox;
    struct tipo_noh *ant;

};
typedef struct tipo_noh Noh;

//prototipaçao de funções
void insere_inicio(Noh**);
void insere_fim(Noh**);
void insere_pos(Noh**, int pos);
int gera_pos(Noh *lista1);
void imprime(Noh*);

//IMPLEMENTAÇÃO---------------------------------------------------

//insere no inicio...............................................
void insere_inicio(Noh **lista1){

    Noh *novo_noh;
    int valor = rand();

    //insere caso a lista esteja vazia
    if (*lista1 == NULL){

        novo_noh = (Noh*) malloc (sizeof(Noh));
        *lista1 = novo_noh;
        novo_noh->prox = NULL;
        novo_noh->ant = NULL;
        novo_noh->valor = valor;

    } else {

        novo_noh = (Noh*) malloc (sizeof(Noh));
        novo_noh->prox = (*lista1);
        novo_noh->ant = NULL;
        novo_noh->valor = valor;
        (*lista1)->ant = novo_noh;
        (*lista1) = novo_noh;
    }
}

//insere no fim.....................................................
void insere_fim(Noh **lista1){

    Noh *novo_noh, *aux;
    int valor = rand();

    if (*lista1 == NULL){
        insere_inicio(lista1);

    } else {

        //att o valor do aux
        for (aux = *lista1; aux->prox != NULL; aux = aux->prox){
        
        }

        novo_noh = (Noh*) malloc (sizeof(Noh));
        novo_noh->prox = NULL;
        novo_noh->valor = valor;
        novo_noh->ant = aux;

        aux->prox = novo_noh;
    }
}

//gera posição aleatória................................................................
int gera_pos(Noh *lista1){

    Noh* aux;
    int cont, pos;
    cont = 0;
    aux = lista1;

    //laço que conta quantos elementos a lista tem
    while(aux->prox != NULL){
        aux= aux->prox;
        cont++;
    }

    while(pos>=cont){
        pos = rand();
    }

    return pos;
}

//insere na posição.............................................................
void insere_pos(Noh **lista1, int pos){

    Noh *novo_noh, *aux;
    int cont = 0;
    int valor = rand();

    aux = *lista1;
    novo_noh = (Noh*) malloc (sizeof(Noh));

    //laço que aponta aux para a posição
    while(aux->prox != NULL && cont < pos){
        aux = aux->prox;
        cont++;
    }

    if (pos == 0){ //insere no inicio
        insere_inicio(lista1);

    } else if (aux->prox == NULL && cont < pos ){ //insere no fim
        insere_fim(lista1);

    } else { //insere quando for outras posicoes
        
        aux->ant->prox = novo_noh;
        novo_noh->ant = aux->ant;
        aux->ant = novo_noh;
        novo_noh->prox = aux;
        novo_noh->valor = valor;
        
    }
}



//imprime lista..................................................................
void imprime (Noh *lista1){

    Noh *aux;

    for (aux = lista1; aux != NULL; aux = aux->prox){
        printf("[ %d ] ", aux->valor);
    }

    printf("\n");

}

//MAIN-------------------------------------------------------------------------------------------

int main(){

    Noh *MinhaLista;
    MinhaLista = NULL;
    int i;
    int cont = 0;
    clock_t tempo;
    srand(time(NULL));

    //INSERIR NO INICIO----------------------------------------------------------------------------------------
    printf("Inserindo valores no inicio da lista...\n");
    tempo = clock();
    //laço para inserir no começo
    for (i = 1; i <= 3334; i ++){
        insere_inicio(&MinhaLista);
        cont++;
    }
    printf("%d valores jah foram inseridos na lista!\n", cont);

    //INSERIR NO FIM-------------------------------------------------------------------------------------------
    printf("Inserindo valores no fim da lista...\n");
    //laço para inserir no final
    for (i = 1; i <= 3333; i ++){ // 1/3 = 3333 -> de 0 a 3332 tem 3333
        insere_fim(&MinhaLista);   
        cont++; 
    }
    printf("%d valores jah foram inseridos na lista!\n", cont);
    
    //INSERIR NA POSIÇÃO----------------------------------------------------------------------------------------
    printf("Inserindo valores em posicoes aleatorias da lista...\n");
    //laço para inserir em uma posição aleatória
    for (i = 1; i <= 3333; i ++){ // 1/3 = 3333 -> de 0 a 3332 tem 3333
        insere_pos(&MinhaLista, gera_pos(MinhaLista)); 
        cont++;   
    }
    tempo = clock() - tempo;
    printf("%d valores jah foram inseridos na lista!\n", cont);

    //imprime
    //imprime(MinhaLista);

    //verifica se a lista tem 10000 valores
    printf("A lista tem %d valores no total!\n", cont);
    printf("O tempo de processamento durou %lf milissegundos\n\n", ((double)tempo) / ((CLOCKS_PER_SEC/1000)));

}