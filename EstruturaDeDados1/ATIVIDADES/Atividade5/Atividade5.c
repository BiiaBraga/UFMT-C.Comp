//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include<time.h>

//struct de lista
struct tipo_lista {
    int *lista;
    int capacidade;
    int cont;
};
typedef struct tipo_lista Lista;

//variavel global
long int QtdTrocasQuick = 0;
long int QtdTrocasMerge = 0;

//prototipação de funções
void inicializaLista(Lista*, int);
void insere_lista(Lista*, int);
void imprime(Lista);
void le_arquivo(const char*, Lista*);
int verifica_repeticao(int vetor[], int, int);
int gera_aleatorio(int);
void insere_arquivo(int, char*);

void bubbleSort(Lista*);
void shellSort(Lista*);
void insertSort(Lista*);
void mergeSort(Lista*);
void mergeSortRecursivo(int*, int);
void quickSort(Lista*);
void quickSortRecursivo(int*, int , int);

//DESENVOLVIMENTO DAS FUNÇÕES
//inicializa a Lista 
void inicializaLista(Lista *lista1, int tamanho){

    lista1->capacidade = tamanho;
    lista1->cont = 0;

    lista1->lista = (int*) malloc ( sizeof (int) * tamanho);

}

//insere Lista
void insere_lista(Lista *lista1, int valor){
    if (lista1->cont < lista1->capacidade){
        lista1->lista[lista1->cont++] = valor;
    } else {
        printf("[ATENCAO] lista estah cheia. Nenhum valor serah inserido.\n");
    }
}

//imprime a lista 
void imprime(Lista lista1){

    int i;

    for(i = 0; i<lista1.cont; i++){
        printf("[%d] ", lista1.lista[i]);
    }

    printf("\n\n");
}

//le os valores do arquivo e chama função insere_lista
void le_arquivo(const char *path, Lista *lista1){

    FILE* file = fopen(path, "r");
    int i = -1;
    //int cont = 0; 
      
    //verifica se o arquivo estah vazio
    if(file == NULL){
        printf("[ERRO] nao eh possivel abrir o arquivo\n");
        return;
    }

    fscanf(file, "%d", &i); //le o primeiro numero do arquivo.

    //laço ocorre enquanto n chegar no fim do arquivo
    while(!feof(file)){ 

        insere_lista(lista1, i); //chama função insere_lista
        fscanf(file, "%d", &i); //le o proximo numero
        //cont++; //atualiza o contador
    }

    //fecha o arquivo
    fclose(file);
}

int verifica_repeticao(int vetor[], int tam, int number){

    for (int i = 0; i < tam; i++){
        if (vetor[i] == number) {
            return 1; //retorna 1 se tiver repetição
        }
    }

    return 0;
}

//gera numeros aleatorios
int gera_aleatorio(int max){
    int random = (rand() * rand())%max;
    return random;
}

//insere os valores do vetor no arquivo
void insere_arquivo(int tam, char* arquivo){

    int vetor[tam];
    int i, number;
    int max = 999999;

    //laço que insere valores aleatorios no vetor
    for (i = 0; i < tam; i++){
        number = gera_aleatorio(max);

        if (verifica_repeticao(vetor, i, number)==0){
            vetor[i] = number;
        } else{
            i--;
        }
    }

    FILE *file;
    //abre o arquivo
    file = fopen(arquivo, "w");

    //laço que insere no arquivo os valores que estavam no arquivo
    for (i = 0; i < tam; i++){
      
        fprintf(file, "%d\n", vetor[i]);
    }

    //fecha o arquivo
    fclose(file);
}

//MÉTODOS DE ORDENAÇÃO--------------------------------------------------------------------------------------
//metodo bubble sort 
void bubbleSort(Lista *lista1){

    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();
    
    int troca, aux, i;
    unsigned long int QtdTrocas = 0;

    do {
        troca = 0;

        for (i = 0; i < lista1->cont-1; i++){

            if (lista1->lista[i] > lista1->lista[i+1]){
                aux = lista1->lista[i];
                lista1->lista[i] = lista1->lista[i+1];
                lista1->lista[i+1] = aux;
                troca = 1;
                QtdTrocas++;
            }
        }

    } while (troca);

    //imprime a qtd de trocas que o metodo bubble sort realizou para ordenar esta lista
    printf("Este metodo realizou %lu trocas para ordenar esta lista\n", QtdTrocas);

    clock_t end = clock();
 
    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;
 
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

}

//metodo shell sort 
void shellSort (Lista *lista1){

    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();

    int long QtdTrocas = 0;
    int i, aux;
    int salto = (int)lista1->cont/2;

    while (salto > 1){

        for (i = 0; i+salto < lista1->cont; i++){

            if(lista1->lista[i] > lista1->lista[i+salto]){
                aux = lista1->lista[i];
                lista1->lista[i] = lista1->lista[i+salto];
                lista1->lista[i+salto] = aux;
                QtdTrocas ++;
            }
        }

        salto = (int) salto/2;
    }

    //printf("parte 1: \n");
    //imprime(*lista1);

    //parte 2 (bubble sort)
    int troca, aux2, j;

    do {
        troca = 0;

        for (j = 0; j < lista1->cont-1; j++){

            if (lista1->lista[j] > lista1->lista[j+1]){
                aux2 = lista1->lista[j];
                lista1->lista[j] = lista1->lista[j+1];
                lista1->lista[j+1] = aux2;
                troca = 1;
                QtdTrocas++;
            }
        }

    } while (troca); 

    //imprime a qtd de trocas que o metodo realizou para ordenar esta lista
    printf("Este metodo realizou %ld trocas para ordenar esta lista\n", QtdTrocas);
    

    clock_t end = clock();
 
    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;
 
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

}

//metodo insert sort 
void insertSort (Lista *lista1){

    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();

    Lista listaOrdenada;
    inicializaLista (&listaOrdenada, lista1->capacidade); 
	
	int pos_lst, i;
    unsigned long int QtdTrocas = 0;

   //Percorre cada valor da lista desordenada, inserindo na lista nova(ordenada)
    for(i=0; i<lista1->cont; i++){
        pos_lst = listaOrdenada.cont;
        while((pos_lst > 0) && (lista1->lista[i]<listaOrdenada.lista[pos_lst-1])){
            listaOrdenada.lista[pos_lst] = listaOrdenada.lista[pos_lst-1];
            pos_lst--;
            QtdTrocas++;
        }
        listaOrdenada.lista[pos_lst] = lista1->lista[i];
        listaOrdenada.cont++;
    }

    for (i = 0; i != lista1->cont ; i++){
        lista1->lista[i] = listaOrdenada.lista[i];
    }

    //imprime a qtd de trocas que o metodo realizou para ordenar esta lista
    printf("Este metodo realizou %lu trocas para ordenar esta lista\n", QtdTrocas);

    clock_t end = clock();
 
    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;
 
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);
}

//metodo merge Sort (part1)..
void mergeSort (Lista *lista1) {

    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();

    QtdTrocasMerge = 0;

    mergeSortRecursivo(lista1->lista, lista1->cont);

    printf("Este metodo realizou %ld trocas para ordenar esta lista\n", QtdTrocasMerge);

    clock_t end = clock();
 
    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;
 
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

}

//metodo merge sort (part2)
void mergeSortRecursivo(int vetor[], int tamanho){

    //primeira parte do algoritimo consiste na quebra da lista em 2 partes, ate que nao seja mais possivel a quebra.
    int i, j, meio, *vet_aux, pos_aux;

    if(tamanho > 1){//Verifica se eh possivel dividir
        //processo de QUEBRA
        meio = (int) tamanho / 2;
        mergeSortRecursivo(&vetor[0], meio); //priemira metade
        mergeSortRecursivo(&vetor[meio], tamanho-meio); //segunda metade

        //Processo de MERGE
        //Aloca um vetor auxiliar para montar o vetor resultado do merge
        vet_aux = (int*) malloc(sizeof(int)*tamanho);
        i = 0;
        j = meio;
        pos_aux = 0;

        //Percorre cada metade do vetor, realizando o merge
        while ((i < meio) && (j < tamanho)){
            if(vetor[i] < vetor[j]){
                vet_aux[pos_aux++] = vetor[i++];
            } else {
                vet_aux[pos_aux++] = vetor[j++];
                QtdTrocasMerge++;
                //printf("realizou uma troca");
            }
        }

        //Verifica se uma das sub-listas foi finalizada e copia
        while ( i < meio){
            vet_aux[pos_aux++] = vetor[i++];
        }
        while ( j < tamanho){
            vet_aux[pos_aux++] = vetor[j++];
        }
        //Copia o vetor auxiliar para o vetor original
        for (i=0; i<tamanho; i++){
            vetor[i] = vet_aux[i];
        }
        free(vet_aux); //libera memoria do vetor auxiliar
    }

}

//metodo quick Sort (part1)
void quickSort(Lista *lista1){

    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();

    QtdTrocasQuick = 0;

    quickSortRecursivo(lista1->lista, 0, lista1->cont-1);

    printf("Este metodo realizou %ld trocas para ordenar esta lista\n", QtdTrocasQuick);

    clock_t end = clock();
 
    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;
 
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

}

//metodo quick Sort (part2)
void quickSortRecursivo(int *vetor, int inicio, int fim){

    int i, j, meio, pivo, aux;

    //escolhe como pivo o elemento do meio
    meio = (int) (fim- inicio)/2;
    pivo = vetor[meio];

    i = inicio;
    j = fim;

    //verifica se os elementos da esquerda sao menores e os da sdieta sao maiores, trocando quendo necessario ateh que i e j se encontrem
    while (i<j){
        
        while (vetor[i] < pivo){
            i++;
        }

        while (vetor[j] > pivo){
            j--;
        }

        if (i < j) {
            aux = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = aux;
            QtdTrocasQuick++;
        }
    }

    //realiza a chamada recursiva para cada parte
    if (j-1 > inicio) {
        printf("realizando quebra\n");
        quickSortRecursivo(vetor, inicio, j-1);
    }

    //chamada recursiva para a segunda parte (depois do pivo)
    if (i+1 < fim) {
        printf("realizando quebra\n");
        quickSortRecursivo(vetor, i+1, fim);
    }

}

//MAIN-------------------------------------------------------------------------------------------------------
int main(){

    //gera e insere os numeros aleatorias nos arquivos
    srand( time(NULL));
    
    //arquivos com 1000
    insere_arquivo(1000, "1000-arq1.txt");
    insere_arquivo(1000, "1000-arq2.txt");
    insere_arquivo(1000, "1000-arq3.txt");
    insere_arquivo(1000, "1000-arq4.txt");
    insere_arquivo(1000, "1000-arq5.txt");

    //arquivos com 10000
    insere_arquivo(10000, "10000-arq6.txt");
    insere_arquivo(10000, "10000-arq7.txt");
    insere_arquivo(10000, "10000-arq8.txt");
    insere_arquivo(10000, "10000-arq9.txt");
    insere_arquivo(10000, "10000-arq10.txt");

    //arquivos com 100000
    insere_arquivo(100000, "100000-arq11.txt");
    insere_arquivo(100000, "100000-arq12.txt");
    insere_arquivo(100000, "100000-arq13.txt");
    insere_arquivo(100000, "100000-arq14.txt");
    insere_arquivo(100000, "100000-arq15.txt");


    //cria 15 listas
    //listas com 1000
    Lista lista1;
    inicializaLista(&lista1, 1000);
    Lista lista2;
    inicializaLista(&lista2, 1000);
    Lista lista3;
    inicializaLista(&lista3, 1000);
    Lista lista4;
    inicializaLista(&lista4, 1000);
    Lista lista5;
    inicializaLista(&lista5, 1000);

    //lista com 10000
    Lista lista6;
    inicializaLista(&lista6, 10000);
    Lista lista7;
    inicializaLista(&lista7, 10000);
    Lista lista8;
    inicializaLista(&lista8, 10000);
    Lista lista9;
    inicializaLista(&lista9, 10000);
    Lista lista10;
    inicializaLista(&lista10, 10000);

    //lista com 100000
    Lista lista11;
    inicializaLista(&lista11, 100000);
    Lista lista12;
    inicializaLista(&lista12, 100000);
    Lista lista13;
    inicializaLista(&lista13, 100000);
    Lista lista14;
    inicializaLista(&lista14, 100000);
    Lista lista15;
    inicializaLista(&lista15, 100000);

    //le os arquivos e insere nas listas
    //arquivos com 1000
    le_arquivo("1000-arq1.txt", &lista1);
    le_arquivo("1000-arq2.txt", &lista2);
    le_arquivo("1000-arq3.txt", &lista3);
    le_arquivo("1000-arq4.txt", &lista4);
    le_arquivo("1000-arq5.txt", &lista5);

    //arquivos com 10000
    le_arquivo("10000-arq6.txt", &lista6);
    le_arquivo("10000-arq7.txt", &lista7);
    le_arquivo("10000-arq8.txt", &lista8);
    le_arquivo("10000-arq9.txt", &lista9);
    le_arquivo("10000-arq10.txt", &lista10);

    //arquivos com 100000
    le_arquivo("100000-arq11.txt", &lista11);
    le_arquivo("100000-arq12.txt", &lista12);
    le_arquivo("100000-arq13.txt", &lista13);
    le_arquivo("100000-arq14.txt", &lista14);
    le_arquivo("100000-arq15.txt", &lista15);


    //chama os métodos de ordenação

    //bubble sort
    /*printf("------------BUBBLE SORT-----------\n");
    bubbleSort(&lista1);
    bubbleSort(&lista2);
    bubbleSort(&lista3);
    bubbleSort(&lista4);
    bubbleSort(&lista5);
    bubbleSort(&lista6);
    bubbleSort(&lista7);
    bubbleSort(&lista8);
    bubbleSort(&lista9);
    bubbleSort(&lista10);
    bubbleSort(&lista11);
    bubbleSort(&lista12);
    bubbleSort(&lista13);
    bubbleSort(&lista14);
    bubbleSort(&lista15);*/
    
    //shell sort
    /*printf("------------SHELL SORT-----------\n");
    shellSort(&lista1);
    shellSort(&lista2);
    shellSort(&lista3);
    shellSort(&lista4);
    shellSort(&lista5);
    shellSort(&lista6);
    shellSort(&lista7);
    shellSort(&lista8);
    shellSort(&lista9);
    shellSort(&lista10);
    shellSort(&lista11);
    shellSort(&lista12);
    shellSort(&lista13);
    shellSort(&lista14);
    shellSort(&lista15);*/
    
    //insert sort
    /*printf("------------INSERT SORT-----------\n");
    insertSort(&lista1);
    insertSort(&lista2);
    insertSort(&lista3);
    insertSort(&lista4);
    insertSort(&lista5);
    insertSort(&lista6);
    insertSort(&lista7);
    insertSort(&lista8);
    insertSort(&lista9);
    insertSort(&lista10);
    insertSort(&lista11);
    insertSort(&lista12);
    insertSort(&lista13);
    insertSort(&lista14);
    insertSort(&lista15);
    */

    //merge sort
    /*printf("------------MERGE SORT-----------\n");
    mergeSort(&lista1);
    mergeSort(&lista2);
    mergeSort(&lista3);
    mergeSort(&lista4);
    mergeSort(&lista5);
    mergeSort(&lista6);
    mergeSort(&lista7);
    mergeSort(&lista8);
    mergeSort(&lista9);
    mergeSort(&lista10);
    mergeSort(&lista11);
    mergeSort(&lista12);
    mergeSort(&lista13);
    mergeSort(&lista14);
    mergeSort(&lista15);*/
    
    //quick sort
    /*printf("------------QUICK SORT-----------\n");
    quickSort(&lista1);
    quickSort(&lista2);
    quickSort(&lista3);
    quickSort(&lista4);
    quickSort(&lista5);
    quickSort(&lista6);
    quickSort(&lista7);
    quickSort(&lista8);
    quickSort(&lista9);
    quickSort(&lista10);
    quickSort(&lista11);
    quickSort(&lista12);
    quickSort(&lista13);
    quickSort(&lista14);
    quickSort(&lista15);*/

    //imprime(lista1);
}