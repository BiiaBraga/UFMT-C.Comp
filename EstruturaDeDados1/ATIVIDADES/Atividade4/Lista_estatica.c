//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//criaçào de constante
#define N 10000

//struct
struct tipo_lista {
    int lista[N];
    int cont;
};
typedef struct tipo_lista Lista;

//prototipação
int verifica_cheio(Lista);
void insere_inicio(Lista*);
void insere_fim(Lista*);
void insere_pos(Lista*, int pos);
void imprime(Lista);

//IMPLEMENTAÇÃO--------------------------------------------------------------------------------

//verifica se a lista estah cheia..............................................................
int verifica_cheio(Lista lista1){

    if (lista1.cont == N){
        return 1;
    } else {
        return 0;
    }
}

//insere no inicio.............................................................................
void insere_inicio(Lista *lista1){

    insere_pos(lista1, 0);

}

//insere no fim.................................................................................
void insere_fim(Lista *lista1){

   insere_pos(lista1, lista1->cont);

}

//insere em uma posição aleatória...............................................................
void insere_pos(Lista *lista1, int pos){

    if(verifica_cheio(*lista1) == 1){
        printf("ERRO, LISTA CHEIA\n");
    }

    int i;
    int valor = rand();g

    for(i = lista1->cont - 1;i >= pos; i--){
        lista1->lista[i+1] = lista1->lista[i];
        
    }

    lista1->lista[pos] = valor;
    lista1->cont++;
}

void imprime(Lista lista1){

    int i;

    for(i = 0; i<lista1.cont; i++){
        printf("[%d] ", lista1.lista[i]);
    }

    printf("\n\n");
}

//MAIN-------------------------------------------------------------------------------------------
int main(){

    Lista MinhaLista;
    MinhaLista.cont = 0;
    int i;
    int pos;
    clock_t tempo;
    srand(time(NULL));

    //INSERIR NO INICIO----------------------------------------------------------------------------------------
    printf("Inserindo valores no inicio da lista...\n");
    tempo = clock();
    //laço para inserir no começo
    for (i = 1; i <= 3334; i ++){ 
        insere_inicio(&MinhaLista); 
    }
    tempo = clock() - tempo;
    printf("%d valores jah foram inseridos na lista!\n\n", MinhaLista.cont);

    //INSERIR NO FIM-------------------------------------------------------------------------------------------
    printf("Inserindo valores no fim da lista...\n");
    //laço para inserir no final
    for (i = 1; i <= 3333; i ++){ 
        insere_fim(&MinhaLista);        
    }
    tempo = clock() - tempo;
    printf("%d valores jah foram inseridos na lista!\n\n", MinhaLista.cont);

    
    //INSERIR NA POSIÇÃO----------------------------------------------------------------------------------------
    printf("Inserindo valores em posicoes aleatorias da lista...\n");
    //laço para inserir em uma posição aleatória
    for (i = 1; i <= 3333; i ++){ 
        pos = rand()% 6667+i;
        insere_pos(&MinhaLista, pos); 
    }
    tempo = clock() - tempo;
    printf("%d valores jah foram inseridos na lista!\n\n", MinhaLista.cont);
    

    //imprime
    //imprime(MinhaLista);
    
    //verifica se a lista tem 10000 valores
    printf("A lista tem %d valores!\n", MinhaLista.cont);
    printf("O tempo de processamento eh %lf milissegundos\n\n", ((double)tempo) / ((CLOCKS_PER_SEC/1000)));
      
}

