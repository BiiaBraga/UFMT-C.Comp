//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//struct
struct tipo_noh{
    int valor;
    struct tipo_noh *prox;
};
typedef struct tipo_noh Noh;

//prototipação
void insere_inicio(Noh**);
void insere_fim(Noh**);
void insere_pos(Noh**, int pos);
int gera_pos(Noh*);
void imprime(Noh*);

//IMPLEMENTAÇÃO--------------------------------------------------------------------------------

//insere no inicio............................................................
void insere_inicio(Noh **lista1){

    int valor = rand();
    Noh *novo_noh;
    novo_noh = (Noh*) malloc (sizeof(Noh));
    novo_noh->valor = valor;

    if ((*lista1) == NULL){ //lista esta vazia
        (*lista1) = novo_noh;
        novo_noh->prox = NULL;

    } else {
        novo_noh->prox = (*lista1);
        (*lista1) = novo_noh;
    }
}

//insere no fim...............................................................
void insere_fim(Noh **lista1){

    Noh *novo_noh;
    Noh *aux;
    aux = (*lista1);
    

    if(*lista1 == NULL){
        insere_inicio(lista1);

    } else {

        int valor = rand();
        novo_noh = (Noh*) malloc (sizeof(Noh));
        novo_noh->valor = valor;
        novo_noh->prox = NULL;

        while (aux->prox != NULL){
            aux = aux->prox;
        }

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

//insere na pos.................................................................
void insere_pos(Noh **lista1, int pos) {
    int cont = 0;
    Noh *aux, *ant, *novo_no;
    int valor = rand();

    if (pos == 0) {
        insere_inicio(lista1);

    } else if (pos > 0) {

        cont = 0;
        aux = (*lista1);

        while ( (aux != NULL) && (cont < pos) ) {
            ant = aux;
            aux = aux->prox;
            cont++;
        }

        //Verifica se a posicao correta foi alcancada
        if ( (cont == pos)) {
            novo_no = (Noh*) malloc(sizeof(Noh));
            novo_no->prox = aux;
            novo_no->valor = valor;
            ant->prox = novo_no;
        }
    }
}


//imprime
void imprime(Noh *lista1){

    while((lista1) != NULL){
        printf("[ %d ] ", (lista1)->valor);
        lista1 = (lista1)->prox;
    }

    printf("\n\n");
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
    printf("%d valores jah foram inseridos na lista!\n\n", cont);

    //INSERIR NO FIM-------------------------------------------------------------------------------------------
    printf("Inserindo valores no fim da lista...\n");
    //laço para inserir no final
    for (i = 1; i <= 3333; i ++){ 
        insere_fim(&MinhaLista);   
        cont++; 
    }
    printf("%d valores jah foram inseridos na lista!\n\n", cont);
    
    //INSERIR NA POSIÇÃO----------------------------------------------------------------------------------------
    printf("Inserindo valores em posicoes aleatorias da lista...\n");
    //laço para inserir em uma posição aleatória
    for (i = 1; i <= 3333; i ++){ 
        insere_pos(&MinhaLista, gera_pos(MinhaLista)); 
        cont++;   
    }
    tempo = clock() - tempo;
    printf("%d valores jah foram inseridos na lista!\n\n", cont);
    

    //imprime
    //imprime(MinhaLista);

    //verifica se a lista tem 10000 valores
    printf("A lista tem %d valores no total!\n", cont);
    printf("O tempo de processamento durou %lf milissegundos\n\n", ((double)tempo) / ((CLOCKS_PER_SEC/1000)));
    
}