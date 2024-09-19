//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//struct do heap
struct tipo_heap {
    int *heap;
    int capacidade;
    int cont;
};
typedef struct tipo_heap Heap;

//prototipação de funções
void inicializaHeap(Heap*, int);
void imprime(Heap);
int pai(int);
int filhoEsq(int);
int filhoDir(int);
void insereHeapMax(Heap*, int);
int removeHeapMax(Heap*);
void sobeHeapMax(Heap*, int);
void desceHeapMax(Heap*, int);
void insereHeapMin(Heap*, int);
int removeHeapMin(Heap*);
void sobeHeapMin(Heap*, int);
void desceHeapMin(Heap*, int);

//DESENVOLVIMENTO DAS FUNÇÕES

//inicializa o Heap 
void inicializaHeap(Heap *heap1, int tamanho){

    heap1->capacidade = tamanho;
    heap1->cont = 0;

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

//MAXIMA------------------------------------------------------------------------------------------------
//insere Heap Max
void insereHeapMax(Heap *heap1, int valor){

    if (heap1->cont < heap1->capacidade){
        
        heap1->heap[heap1->cont++] = valor;
        sobeHeapMax(heap1,heap1->cont-1);

    }
}

//remove Heap Max
int removeHeapMax(Heap *heap1){

    if (heap1->cont > 0){

        int removido;
        removido = heap1->heap[0];
        heap1->heap[0] = heap1->heap[--heap1->cont];
        desceHeapMax(heap1,0);

        return removido;

    } else {

        return -1;
    }
}

//pega o novo valor inserido e compara se é maior que seu pai e vai trocando até o lugar correto
void sobeHeapMax(Heap *heap1, int i){
    int aux;
    while((i>0) && (heap1->heap[pai(i)] < heap1->heap[i])){

        aux = heap1->heap[pai(i)];
        heap1->heap[pai(i)] = heap1->heap[i];
        heap1->heap[i] = aux;

        sobeHeapMax(heap1, pai(i));
    }
}

//Pega o novo valor inserido e compara se é menor que seu pai e vai trocando até o lugar correto
void desceHeapMax(Heap *heap1, int i){
    
    int aux, idx_maior;

    //Verifica se tem os 2 filhos
    if (filhoDir(i) < heap1->cont) {

        //Identifica o filho maior
        if ( heap1->heap[filhoEsq(i)] > heap1->heap[filhoDir(i)] ){
            idx_maior = filhoEsq(i);

        } else {
            idx_maior = filhoDir(i);
        }

        //verifica se o valor precisa descer
        if (heap1->heap[idx_maior] > heap1->heap[i]) {
            aux = heap1->heap[idx_maior];
            heap1->heap[idx_maior] = heap1->heap[i];
            heap1->heap[i] = aux;
            desceHeapMax(heap1, idx_maior);
        }

    } else if (filhoEsq(i) < heap1->cont) {

        idx_maior = filhoEsq(i);

        //verifica se o valor precisa descer
        if (heap1->heap[idx_maior] > heap1->heap[i]) {
            aux = heap1->heap[idx_maior];
            heap1->heap[idx_maior] = heap1->heap[i];
            heap1->heap[i] = aux;
            desceHeapMax(heap1, idx_maior);
        }
    }
}

//MINIMA-------------------------------------------------------------------------------------------------
//insere Heap Min
void insereHeapMin(Heap *heap1, int valor){
    if (heap1->cont < heap1->capacidade){
    heap1->heap[heap1->cont++] = valor;

    sobeHeapMin(heap1,heap1->cont-1);
    }
}

//removeHeapMin
int removeHeapMin(Heap *heap1){

    if (heap1->cont > 0){

        int removido;
        removido = heap1->heap[0];
        heap1->heap[0] = heap1->heap[--heap1->cont];
        desceHeapMin(heap1,0);

        return removido;

    } else {

        return -1;
    }
}

//pega o novo valor inserido e compara se é maior do seu pai e vai trocando até o lugar correto
void sobeHeapMin(Heap *heap1, int i){
    
    int aux;

    while((i>0) && (heap1->heap[pai(i)] > heap1->heap[i])){
        aux = heap1->heap[pai(i)];
        heap1->heap[pai(i)] = heap1->heap[i];
        heap1->heap[i] = aux;

        sobeHeapMin(heap1, pai(i));
    }
}

//Pega o novo valor inserido e compara se é menor que seu pai e vai trocando até o lugar correto
void desceHeapMin(Heap *heap1, int i){

    int aux, idx_menor;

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
        desceHeapMin(heap1, idx_menor);

    } else if (filhoEsq(i) < heap1->cont) {

        idx_menor = filhoEsq(i);
        aux = heap1->heap[idx_menor];
        heap1->heap[idx_menor] = heap1->heap[i];
        heap1->heap[i] = aux;
        desceHeapMin(heap1, idx_menor);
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

    if (escolha == 1){

    //TESTE COM O HEAP MAXIMO

        printf("Criando Heap Maximo...\n");
        Heap meuHeapMax;
        inicializaHeap(&meuHeapMax, 10);

        printf("\nInserindo valores...\n");
        insereHeapMax(&meuHeapMax, 7);
        insereHeapMax(&meuHeapMax, 3);
        insereHeapMax(&meuHeapMax, 6);
        insereHeapMax(&meuHeapMax, 2);
        insereHeapMax(&meuHeapMax, 9);
        insereHeapMax(&meuHeapMax, 10);
        insereHeapMax(&meuHeapMax, 5);
        insereHeapMax(&meuHeapMax, 4);

        printf("HEAP MAXIMO DEPOIS DA INSERÇÃO: \n");
        imprime(meuHeapMax);

        printf("\nRemovendo raiz...\n");
        removeHeapMax(&meuHeapMax);
        printf("HEAP MAXIMO DEPOIS DA REMOÇÃO: \n");
        imprime(meuHeapMax);

        printf("\nTESTE FINALIZADO!\n\n");
    
    } else if (escolha == 2){

        //TESTE COM HEAP MINIMO
        printf("Criando Heap Minimo...\n");
        Heap meuHeapMin;
        inicializaHeap(&meuHeapMin, 10);

        printf("\nInserindo valores...\n");
        insereHeapMin(&meuHeapMin, 7);
        insereHeapMin(&meuHeapMin, 3);
        insereHeapMin(&meuHeapMin, 6);
        insereHeapMin(&meuHeapMin, 2);
        insereHeapMin(&meuHeapMin, 9);
        insereHeapMin(&meuHeapMin, 10);
        insereHeapMin(&meuHeapMin, 5);
        insereHeapMin(&meuHeapMin, 4);

        printf("HEAP MINIMO DEPOIS DA INSERÇÃO: \n");
        imprime(meuHeapMin);

        printf("\nRemovendo raiz...\n");
        removeHeapMin(&meuHeapMin);
        printf("HEAP MINIMO DEPOIS DA REMOÇÃO: \n");
        imprime(meuHeapMin);

        printf("\nTESTE FINALIZADO!\n\n");

    } else {

        printf("[ERRO] OPCAO INVALIDA! NAO FOI POSSIVEL REALIZAR O TESTE!");
    }
}

   