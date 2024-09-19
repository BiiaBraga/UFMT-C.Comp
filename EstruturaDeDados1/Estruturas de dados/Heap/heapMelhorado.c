//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//struct do heap
struct tipo_heap {
    int *heap;
    int capacidade;
    int cont;
    char tipo[6];
};
typedef struct tipo_heap Heap;

//prototipação de funções
void inicializaHeap(Heap*, int, char[]);
void imprime(Heap);
int pai(int);
int filhoEsq(int);
int filhoDir(int);
void insereHeap(Heap*, int);
int removeHeap(Heap*);
void sobeHeap(Heap*, int);
void desceHeap(Heap*, int);

//DESENVOLVIMENTO DAS FUNÇÕES

//inicializa o Heap 
void inicializaHeap(Heap *heap1, int tamanho, char tipo[6]){
    heap1->capacidade = tamanho;
    heap1->cont = 0;
    strcpy(heap1->tipo, tipo);
    heap1->heap = (int*) malloc ( sizeof (int) * tamanho);

}

//imprime 
void imprime(Heap heap1){
     int i;
    for(i = 0; i<heap1.cont; i++){
        printf("[%d] ", heap1.heap[i]);
    }
    printf("\n\n");
}

//calcula a posição do pai
int pai(int indice){

    int pai = (indice-1)/2;
    return pai;
}

//calcula a posição do filho esquerdo
int filhoEsq(int indice){

    int filho = (2*indice)+1;
    return filho;

}

//calcula a posição do filho direito
int filhoDir(int indice){

    int filho = (2*indice)+2;
    return filho;

}

void insereHeap(Heap *heap1, int valor){

    if (strcmp(heap1->tipo, "maximo") == 0){

        if (heap1->cont < heap1->capacidade){
            heap1->heap[heap1->cont++] = valor;
            sobeHeap(heap1,heap1->cont-1);
        }

    } else if (strcmp(heap1->tipo, "minimo") == 0){

        if (heap1->cont < heap1->capacidade){
            heap1->heap[heap1->cont++] = valor;
            sobeHeap(heap1,heap1->cont-1);
        }
    }
}

int removeHeap(Heap *heap1){

    if (strcmp(heap1->tipo, "maximo") == 0){
        
        if (heap1->cont > 0){

            int removido;
            removido = heap1->heap[0];
            heap1->heap[0] = heap1->heap[--heap1->cont];
            desceHeap(heap1,0);

            return removido;

        } else {

            return -1;
        }

    } else if (strcmp(heap1->tipo, "minimo") == 0){
        
        if (heap1->cont > 0){

            int removido;
            removido = heap1->heap[0];
            heap1->heap[0] = heap1->heap[--heap1->cont];
            desceHeap(heap1,0);

            return removido;

        } else {

            return -1;
        }
    } else {
        return -1;
    }
}

//pega o novo valor inserido e compara se é maior ou menor que seu pai e vai trocando até o lugar correto
void sobeHeap(Heap *heap1, int i){

    int aux;

    if (strcmp(heap1->tipo, "maximo") == 0){

        while((i>0) && (heap1->heap[pai(i)] < heap1->heap[i])){

            aux = heap1->heap[pai(i)];
            heap1->heap[pai(i)] = heap1->heap[i];
            heap1->heap[i] = aux;

            sobeHeap(heap1, pai(i));
        }
    } else if(strcmp(heap1->tipo, "minimo") == 0){

        while((i>0) && (heap1->heap[pai(i)] > heap1->heap[i])){

            aux = heap1->heap[pai(i)];
            heap1->heap[pai(i)] = heap1->heap[i];
            heap1->heap[i] = aux;

            sobeHeap(heap1, pai(i));
        }
    }
}

//Pega o novo valor inserido e compara se é menor ou maior que seu pai e vai trocando até o lugar correto
void desceHeap(Heap *heap1, int i){

    int aux;

    if (strcmp(heap1->tipo, "maximo") == 0){

        int idx_maior;

        //Verifica se tem os 2 filhos
        if (filhoDir(i) < heap1->cont) {

            //Identifica o filho maior
            if ( heap1->heap[filhoEsq(i)] > heap1->heap[filhoDir(i)] ){
                idx_maior = filhoEsq(i);

            } else {
                idx_maior = filhoDir(i);
            }

            aux = heap1->heap[idx_maior];
            heap1->heap[idx_maior] = heap1->heap[i];
            heap1->heap[i] = aux;
            desceHeap(heap1, idx_maior);

        } else if (filhoEsq(i) < heap1->cont) {

            idx_maior = filhoEsq(i);
            aux = heap1->heap[idx_maior];
            heap1->heap[idx_maior] = heap1->heap[i];
            heap1->heap[i] = aux;
            desceHeap(heap1, idx_maior);
        }

    } else if (strcmp(heap1->tipo, "minimo") == 0){

        int idx_menor;

        //Verifica se tem os 2 filhos
        if (filhoDir(i) < heap1->cont) {

            //Identifica o filho maior
            if ( heap1->heap[filhoEsq(i)] < heap1->heap[filhoDir(i)] ){
                idx_menor = filhoEsq(i);

            } else {
                idx_menor = filhoDir(i);
            }

            aux = heap1->heap[idx_menor];
            heap1->heap[idx_menor] = heap1->heap[i];
            heap1->heap[i] = aux;
            desceHeap(heap1, idx_menor);

        } else if (filhoEsq(i) < heap1->cont) {

            idx_menor = filhoEsq(i);
            aux = heap1->heap[idx_menor];
            heap1->heap[idx_menor] = heap1->heap[i];
            heap1->heap[i] = aux;
            desceHeap(heap1, idx_menor);
        }
    }

}

//MAIN----------------------------------------------------------------------------------------------------
int main(){

    //INTRODUÇÃO
    printf("\n\n");
    printf("          P  /_\\  P                                   \n");
    printf("         /_\\_|_|_/_\\                                 \n");
    printf("     n_n | ||. .|| | n_n           Bem vindo ao        \n");
    printf("     |_|_|nnnn nnnn|_|_|      meu código sobre Heap!   \n");
    printf("    |" "  |  |_|  |"  " |                              \n");
    printf("    |_____| ' _ ' |_____|                              \n");
    printf("          \\__|_|__/                                   \n");
    printf("\n\n");

    int escolha;

    //MENU PARA ESCOLHER QUAL HEAP IRA SER TESTADO
    printf("Escolha qual heap deseja testar: \n\n");
    printf("1. Heap Maxima\n");
    printf("2. Heap Minima\n\n");

    scanf("%d", &escolha);

    Heap meuHeap;

    switch(escolha){
        

        case 1:
            printf("Criando Heap Maximo...\n");
            inicializaHeap(&meuHeap, 10,"maximo");
            break;

        case 2:
            printf("Criando Heap Minimo...\n");
            inicializaHeap(&meuHeap, 10,"minimo");
            break;
    }

    printf("\nInserindo valores...\n");
            insereHeap(&meuHeap, 7);
            insereHeap(&meuHeap, 3);
            insereHeap(&meuHeap, 6);
            insereHeap(&meuHeap, 2);
            insereHeap(&meuHeap, 9);
            insereHeap(&meuHeap, 10);
            insereHeap(&meuHeap, 5);
            insereHeap(&meuHeap, 4);

            printf("HEAP MAXIMO DEPOIS DA INSERÇÃO: \n");
            imprime(meuHeap);

            printf("\nRemovendo raiz...\n");
            removeHeap(&meuHeap);
            printf("HEAP MAXIMO DEPOIS DA REMOÇÃO: \n");
            imprime(meuHeap);

            printf("\nTESTE FINALIZADO!\n\n");

}

   