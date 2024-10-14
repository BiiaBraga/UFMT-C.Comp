//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//struct de lista
struct tipo_lista {
    int *lista;
    int capacidade;
    int cont;
};
typedef struct tipo_lista Lista;

//struct do heap
struct tipo_heap {
    int *heap;
    int capacidade;
    int cont;
};
typedef struct tipo_heap Heap;

// Variáveis globais para contagem de comparações e trocas
int long comparacoes = 0;
int long trocas = 0;

//prototipação de funções
void inicializaLista(Lista *lista1, int tamanho);
void insere_lista(Lista*, int valor);
void leArquivoEInsereNaLista(const char* nome_arquivo, Lista *lista1);
void imprime_lista_em_arquivo(Lista *lista1, const char *nome_arquivo);
void geraListaInversa(Lista *lista);

void quickSort(Lista*);
void quickSortRecursivo(int*, int , int);
void insertSort(Lista*);
void selectionSort(Lista*);
void mergeSort(Lista*);
void mergeSortRecursivo(int*, int);
void mergeSortHibrido(Lista *lista1);
void mergeSortHibridoRecursivo(int vetor[], int tamanho);
void merge(int vetor[], int meio, int tamanho);

void inicializaHeap(Heap*, int);
int pai(int);
int filhoEsq(int);
int filhoDir(int);
void insereHeap(Heap*, int);
int removeHeap(Heap*);
void sobeHeap(Heap*, int);
void desceHeap(Heap*, int);
void HeapSort(Lista*);

//DESENVOLVIMENTO DAS FUNÇÕES

//inicializa a Lista ------------------------------------------------------------------------------------
void inicializaLista(Lista *lista1, int tamanho){

    lista1->capacidade = tamanho;
    lista1->cont = 0;

    lista1->lista = (int*) malloc ( sizeof (int) * tamanho);

}

//insere Lista-------------------------------------------------------------------------------------------
void insere_lista(Lista *lista1, int valor){
    if (lista1->cont < lista1->capacidade){
        lista1->lista[lista1->cont++] = valor;
    } else {
        printf("[ATENCAO] lista estah cheia. Nenhum valor serah inserido.\n");
    }
}

// Função para ler os números do arquivo e inserir na lista ---------------------------------------------
void leArquivoEInsereNaLista(const char* nome_arquivo, Lista *lista1) {
    
    FILE* arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s\n", nome_arquivo);
        return;
    }

    int num;

    // Lê os números do arquivo e insere na lista
    while (fscanf(arquivo, "%d", &num) != EOF) {
        insere_lista(lista1, num);
    }

    // Fechando o arquivo
    fclose(arquivo);
}

// Função para imprimir a lista em um arquivo txt--------------------------------------------------------
void imprime_lista_em_arquivo(Lista *lista1, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "w");  // Abre o arquivo para escrita

    if (arquivo == NULL) {
        printf("[ERRO] Não foi possível abrir o arquivo %s.\n", nome_arquivo);
        return;
    }

    for (int i = 0; i < lista1->cont; i++) {
        fprintf(arquivo, "%d\n", lista1->lista[i]);  // Escreve cada valor da lista no arquivo
    }

    fclose(arquivo);  // Fecha o arquivo
    printf("Lista salva em %s com sucesso!\n", nome_arquivo);
}

// Função para inverter a ordem da lista existente
void geraListaInversa(Lista *lista) {
    int inicio = 0;
    int fim = lista->cont - 1;
    int temp;

    // Inverte os elementos da lista
    while (inicio < fim) {
        temp = lista->lista[inicio];
        lista->lista[inicio] = lista->lista[fim];
        lista->lista[fim] = temp;
        inicio++;
        fim--;
    }
}


//MÉTODOS DE ORDENAÇÃO-----------------------------------------------------------------------------------

//metodo quick Sort (part1)
void quickSort(Lista *lista1){

    comparacoes = 0;  // Zera o contador de comparações
    trocas = 0;       // Zera o contador de trocas
    quickSortRecursivo(lista1->lista, 0, lista1->cont-1);

    // Exibe a quantidade de comparações e trocas
    printf("Quick Sort: %d comparações e %d trocas.\n", comparacoes, trocas);

}

//metodo quick Sort (part2)
void quickSortRecursivo(int *vetor, int inicio, int fim){

    int i, j, meio, pivo, aux;

    //escolhe como pivo o elemento do meio
    meio = inicio + (fim - inicio) / 2;  // Corrigido o cálculo do meio
    pivo = vetor[meio];

    i = inicio;
    j = fim;

    //verifica se os elementos da esquerda sao menores e os da direita sao maiores, trocando quando necessario ateh que i e j se encontrem
    while (i <= j){  // Corrigido para i <= j
        
        while (vetor[i] < pivo){
            i++;
            comparacoes++;
        }

        while (vetor[j] > pivo){
            j--;
            comparacoes++;
        }

        if (i <= j) {
            aux = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = aux;
            trocas++;
            i++;
            j--;
        }
    }

    //realiza a chamada recursiva para cada parte
    if (inicio < j) {
        quickSortRecursivo(vetor, inicio, j);  // Chamada correta
    }

    if (i < fim) {
        quickSortRecursivo(vetor, i, fim);  // Chamada correta
    }

}

//metodo insert sort 
void insertSort (Lista *lista1){

    Lista listaOrdenada;
    inicializaLista (&listaOrdenada, lista1->capacidade); 
	
	int pos_lst, i;
    comparacoes = 0;
    trocas = 0;

   //Percorre cada valor da lista desordenada, inserindo na lista nova(ordenada)
    for(i=0; i<lista1->cont; i++){
        pos_lst = listaOrdenada.cont;
        while((pos_lst > 0) && (lista1->lista[i]<listaOrdenada.lista[pos_lst-1])){
            comparacoes++;
            listaOrdenada.lista[pos_lst] = listaOrdenada.lista[pos_lst-1];
            pos_lst--;
            trocas++;
        }
        comparacoes++;
        listaOrdenada.lista[pos_lst] = lista1->lista[i];
        listaOrdenada.cont++;
        trocas++;
    }

    for (i = 0; i != lista1->cont ; i++){
        lista1->lista[i] = listaOrdenada.lista[i];
    }

    // Exibe a quantidade de comparações e trocas
    printf("Insert Sort: %d comparações e %d trocas.\n", comparacoes, trocas);
}

//metodo selection sort
void selectionSort(Lista *lista1) {
    int i, j, min, temp;
    int comparacoes = 0;  // Contador de comparações
    int trocas = 0;       // Contador de trocas

    for (i = 0; i < lista1->cont - 1; i++) {
        min = i;
        for (j = i + 1; j < lista1->cont; j++) {
            comparacoes++;
            if (lista1->lista[j] < lista1->lista[min]) {
                min = j;
            }
        }
        if (min != i) {
            // Troca os elementos
            temp = lista1->lista[i];
            lista1->lista[i] = lista1->lista[min];
            lista1->lista[min] = temp;
            trocas++;
        }
    }

    // Exibe a quantidade de comparações e trocas
    printf("Selection Sort: %d comparações e %d trocas.\n", comparacoes, trocas);
}

//metodo merge Sort (part1)
void mergeSort (Lista *lista1) {
    comparacoes = 0;
    trocas = 0;
    mergeSortRecursivo(lista1->lista, lista1->cont);

    // Exibe a quantidade de comparações e trocas
    printf("Merge Sort: %d comparações e %d trocas.\n", comparacoes, trocas);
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
            comparacoes++;
            if(vetor[i] < vetor[j]){
                comparacoes++;
                vet_aux[pos_aux++] = vetor[i++];
                trocas++;
            } else {
                comparacoes++;
                vet_aux[pos_aux++] = vetor[j++];
                trocas++;
            }
        }

        //Verifica se uma das sub-listas foi finalizada e copia
        while ( i < meio){
            vet_aux[pos_aux++] = vetor[i++];
            trocas++;
        }
        while ( j < tamanho){
            vet_aux[pos_aux++] = vetor[j++];
            trocas++;
        }
        //Copia o vetor auxiliar para o vetor original
        for (i=0; i<tamanho; i++){
            vetor[i] = vet_aux[i];
            trocas++;
        }
        free(vet_aux); //libera memoria do vetor auxiliar
    }

}

//metodo mergesort hibrido
void mergeSortHibrido(Lista *lista1) {
    comparacoes = 0;
    trocas = 0;
    mergeSortHibridoRecursivo(lista1->lista, lista1->cont);
    
    // Exibe a quantidade de comparações e trocas
    printf("Merge Sort Hibrido: %d comparações e %d trocas.\n", comparacoes, trocas);
}

//metodo insert sort usado pelo merge hibrido (foi necessario fazer mais um insert por conta da contagem de comparações)
void insertSortdoMerge (Lista *lista1){

    Lista listaOrdenada;
    inicializaLista (&listaOrdenada, lista1->capacidade); 
	
	int pos_lst, i;

   //Percorre cada valor da lista desordenada, inserindo na lista nova(ordenada)
    for(i=0; i<lista1->cont; i++){
        pos_lst = listaOrdenada.cont;
        while((pos_lst > 0) && (lista1->lista[i]<listaOrdenada.lista[pos_lst-1])){
            comparacoes++;
            listaOrdenada.lista[pos_lst] = listaOrdenada.lista[pos_lst-1];
            pos_lst--;
            trocas++;
        }
        comparacoes++;
        listaOrdenada.lista[pos_lst] = lista1->lista[i];
        trocas++;
        listaOrdenada.cont++;
    }

    for (i = 0; i != lista1->cont ; i++){
        lista1->lista[i] = listaOrdenada.lista[i];
    }
}

//metodo recursivo mergesort hibrido
void mergeSortHibridoRecursivo(int vetor[], int tamanho) {
    int meio;

    // para listas pequenas, usa o insertSort
    if (tamanho <= 10) {
        Lista aux;
        aux.lista = vetor;
        aux.cont = tamanho;
        aux.capacidade = tamanho;
        insertSortdoMerge (&aux);
    } else {
        meio = tamanho / 2;
        mergeSortHibridoRecursivo(&vetor[0], meio);
        mergeSortHibridoRecursivo(&vetor[meio], tamanho - meio);
        merge(vetor, meio, tamanho);
    }
}

//função auxiliar para o merge
void merge(int vetor[], int meio, int tamanho) {
    int i, j, pos_aux, *vet_aux;
    i = 0;
    j = meio;
    pos_aux = 0;
    vet_aux = (int*) malloc(sizeof(int)*tamanho);

    while ((i < meio) && (j < tamanho)){
        if (vetor[i] < vetor[j]){
            comparacoes++;
            vet_aux[pos_aux++] = vetor[i++];
            trocas++;
        } else {
            comparacoes++;
            vet_aux[pos_aux++] = vetor[j++];
            trocas++;
        }
    }
    
    while (i < meio){
        vet_aux[pos_aux++] = vetor[i++];
        trocas++;
    }

    while (j < tamanho){
        vet_aux[pos_aux++] = vetor[j++];

        trocas++;
    }

    for (i = 0; i < tamanho; i++){
        vetor[i] = vet_aux[i];
        trocas++;
    }
    free(vet_aux);
}

//HEAP.................................................................
//inicializa o Heap 
void inicializaHeap(Heap *heap1, int tamanho){

    heap1->capacidade = tamanho;
    heap1->cont = 0;

    heap1->heap = (int*) malloc ( sizeof (int) * tamanho);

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

//insere Heap Max
void insereHeap(Heap *heap1, int valor){

    if (heap1->cont < heap1->capacidade){
        
        heap1->heap[heap1->cont++] = valor;
        sobeHeap(heap1,heap1->cont-1);

    }
}

//remove Heap Max
int removeHeap(Heap *heap1){

    if (heap1->cont > 0){

        int removido;
        removido = heap1->heap[0];
        heap1->heap[0] = heap1->heap[--heap1->cont];
        desceHeap(heap1,0);

        return removido;

    } else {

        return -1;
    }
}

//pega o novo valor inserido e compara se é maior que seu pai e vai trocando até o lugar correto
void sobeHeap(Heap *heap1, int i){
    int aux;
    while((i>0) && (heap1->heap[pai(i)] < heap1->heap[i])){

        aux = heap1->heap[pai(i)];
        heap1->heap[pai(i)] = heap1->heap[i];
        heap1->heap[i] = aux;

        sobeHeap(heap1, pai(i));
    }
}

//Pega o novo valor inserido e compara se é menor que seu pai e vai trocando até o lugar correto
void desceHeap(Heap *heap1, int i){
    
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
            desceHeap(heap1, idx_maior);
        }

    } else if (filhoEsq(i) < heap1->cont) {

        idx_maior = filhoEsq(i);

        //verifica se o valor precisa descer
        if (heap1->heap[idx_maior] > heap1->heap[i]) {
            aux = heap1->heap[idx_maior];
            heap1->heap[idx_maior] = heap1->heap[i];
            heap1->heap[i] = aux;
            desceHeap(heap1, idx_maior);
        }
    }
}

void HeapSort(Lista *lista1){

    int i;

    //cria heap auxiliar
    Heap heapAux;
    inicializaHeap(&heapAux, lista1->cont);

    //percorre o heap desordenado colocando os valores ordenados no heap aux
    for (i = 0; i < lista1->cont; i++){
        insereHeap(&heapAux, lista1->lista[i]);
    }
   
    //sobrescreve a lista desordenada com elementos removidos do heap, realizando a ordenação
    for (i = lista1->cont-1; i>=0; i --) {
        lista1->lista[i] = removeHeap(&heapAux);
    }
}    

//MAIN------------------------------------------------------------------------------------------------------
int main(){

    //INTRODUÇÃO
    printf("\n\n");
    printf("          P  /_\\  P                                     \n");
    printf("         /_\\_|_|_/_\\                                   \n");
    printf("     n_n | ||. .|| | n_n             Bem vindo ao        \n");
    printf("     |_|_|nnnn nnnn|_|_|     meu código sobre analise de \n");
    printf("    |" "  |  |_|  |"  " |       metodos de ordenacao!    \n");
    printf("    |_____| ' _ ' |_____|                                \n");
    printf("          \\__|_|__/                                     \n");
    printf("\n\n");

    //variaveis
    clock_t start, end;
    double tempoExecucao;

    //cria as listas inicias não ordenadas (aleatórias)
    Lista ListaQuick100k, ListaQuick1M, ListaQuick10M;
    Lista ListaInsert100k, ListaInsert1M, ListaInsert10M;
    Lista ListaSelection100k, ListaSelection1M, ListaSelection10M;
    Lista ListaMerge100k, ListaMerge1M, ListaMerge10M;
    Lista ListaMergeHibrido100k, ListaMergeHibrido1M, ListaMergeHibrido10M;
    Lista ListaHeap100k, ListaHeap1M, ListaHeap10M;

    //inicializa as listas de 100k
    inicializaLista(&ListaQuick100k, 100000);
    inicializaLista(&ListaInsert100k, 100000);
    inicializaLista(&ListaSelection100k, 100000);
    inicializaLista(&ListaMerge100k, 100000);
    inicializaLista(&ListaMergeHibrido100k, 100000);
    inicializaLista(&ListaHeap100k, 100000);

    //inicializa as listas de 1M
    inicializaLista(&ListaQuick1M, 1000000);
    inicializaLista(&ListaInsert1M, 1000000);
    inicializaLista(&ListaSelection1M, 1000000);
    inicializaLista(&ListaMerge1M, 1000000);
    inicializaLista(&ListaMergeHibrido1M, 1000000);
    inicializaLista(&ListaHeap1M, 1000000);

    //inicializa as listas de 10M
    inicializaLista(&ListaQuick10M, 10000000);
    inicializaLista(&ListaInsert10M, 10000000);
    inicializaLista(&ListaSelection10M, 10000000);
    inicializaLista(&ListaMerge10M, 10000000);
    inicializaLista(&ListaMergeHibrido10M, 10000000);
    inicializaLista(&ListaHeap10M, 10000000);

    //ORDENANDO AS LISTA ALEATÓRIAS----------------------------------------------------------------
    printf("##--------------LISTA ALEATÓRIA--------------##\n\n\n");

    //ordena lista de 100k, 1M e 10M por Quick sort..............................
    printf("            ......QUICK SORT......       \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (QUICK)...\n\n");
    leArquivoEInsereNaLista("100k.txt", &ListaQuick100k);
    leArquivoEInsereNaLista("1M.txt", &ListaQuick1M);
    leArquivoEInsereNaLista("10M.txt", &ListaQuick10M);

    printf("___Lista de 100k___\n");
    start = clock();
    quickSort(&ListaQuick100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n\n___Lista de 1M___\n");
    start = clock();
    quickSort(&ListaQuick1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n\n___Lista de 10M___\n");
    start = clock();
    quickSort(&ListaQuick10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);
    
    //ordena lista de 100k, 1M e 10M por Insert sort..............................
    printf("            ......INSERT SORT......       \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (INSERT)...\n\n");
    leArquivoEInsereNaLista("100k.txt", &ListaInsert100k);
    leArquivoEInsereNaLista("1M.txt", &ListaInsert1M);
    leArquivoEInsereNaLista("10M.txt", &ListaInsert10M);

    printf("___Lista de 100k___\n");
    start = clock();
    insertSort(&ListaInsert100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n\n___Lista de 1M___\n");
    start = clock();
    insertSort(&ListaInsert1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n\n___Lista de 10M___\n");
    start = clock();
    insertSort(&ListaInsert10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Selection sort..............................
    printf("            ......SELECTION SORT......       \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (SELECTION)...\n\n");
    leArquivoEInsereNaLista("100k.txt", &ListaSelection100k);
    leArquivoEInsereNaLista("1M.txt", &ListaSelection1M);
    leArquivoEInsereNaLista("10M.txt", &ListaSelection10M);

    printf("___Lista de 100k___\n");
    start = clock();
    selectionSort(&ListaSelection100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    selectionSort(&ListaSelection1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    selectionSort(&ListaSelection10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Merge sort..................................
    printf("            ......MERGE SORT......       \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (MERGE)...\n\n");
    leArquivoEInsereNaLista("100k.txt", &ListaMerge100k);
    leArquivoEInsereNaLista("1M.txt", &ListaMerge1M);
    leArquivoEInsereNaLista("10M.txt", &ListaMerge10M);

    printf("___Lista de 100k___\n");
    start = clock();
    mergeSort(&ListaMerge100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    mergeSort(&ListaMerge1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    mergeSort(&ListaMerge10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Merge sort hibrido..........................
    printf("      ......MERGE SORT HIBRIDO......    \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (MERGE HIBRIDO)...\n\n");
    leArquivoEInsereNaLista("100k.txt", &ListaMergeHibrido100k);
    leArquivoEInsereNaLista("1M.txt", &ListaMergeHibrido1M);
    leArquivoEInsereNaLista("10M.txt", &ListaMergeHibrido10M);

    printf("___Lista de 100k___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Heap sort...................................
    printf("            ......HEAP SORT......       \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (HEAP)...\n\n");
    leArquivoEInsereNaLista("100k.txt", &ListaHeap100k);
    leArquivoEInsereNaLista("1M.txt", &ListaHeap1M);
    leArquivoEInsereNaLista("10M.txt", &ListaHeap10M);

    printf("___Lista de 100k___\n");
    start = clock();
    HeapSort(&ListaHeap100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    HeapSort(&ListaHeap1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    HeapSort(&ListaHeap10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);
   

    //ORDENANDO AS LISTA ORDENADA----------------------------------------------------------------
    printf("\n\n\n##--------------LISTA ORDENADA--------------##\n\n\n"); //MELHOR CASO

    
    //ordena lista de 100k, 1M e 10M por Quick sort..............................
    printf("            ......QUICK SORT......       \n\n");

    printf("___Lista de 100k___\n");
    start = clock();
    quickSort(&ListaQuick100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);
    
    printf("\n___Lista de 1M___\n");
    start = clock();
    quickSort(&ListaQuick1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);
    
    printf("\n___Lista de 10M___\n");
    start = clock();
    quickSort(&ListaQuick10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);
    

    //ordena lista de 100k, 1M e 10M por Insert sort..............................
    printf("            ......INSERT SORT......       \n\n");

    printf("___Lista de 100k___\n");
    start = clock();
    insertSort(&ListaInsert100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    insertSort(&ListaInsert1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);
    

    printf("\n___Lista de 10M___\n");
    start = clock();
    insertSort(&ListaInsert10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);
    
    
    
    //ordena lista de 100k, 1M e 10M por Selection sort..............................
    printf("            ......SELECTION SORT......       \n\n");

    printf("___Lista de 100k___\n");
    start = clock();
    selectionSort(&ListaSelection100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    selectionSort(&ListaSelection1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    selectionSort(&ListaSelection10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    

    //ordena lista de 100k, 1M e 10M por Merge sort..................................
    printf("            ......MERGE SORT......       \n\n");

    printf("___Lista de 100k___\n");
    start = clock();
    mergeSort(&ListaMerge100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    mergeSort(&ListaMerge1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    mergeSort(&ListaMerge10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Merge sort hibrido..........................
    printf("      ......MERGE SORT HIBRIDO......    \n\n");

    printf("___Lista de 100k___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Heap sort...................................
    printf("            ......HEAP SORT......       \n\n");

    printf("___Lista de 100k___\n");
    start = clock();
    HeapSort(&ListaHeap100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    HeapSort(&ListaHeap1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    HeapSort(&ListaHeap10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);
    
   

    //ORDENANDO AS LISTA DESCRESCENTE------------------------------------------------------------
    printf("\n\n\n##--------------LISTA ORDENADA DESCRECENTEMENTE--------------##\n\n\n");
   
    //ordena lista de 100k, 1M e 10M por Quick sort..............................
    printf("            ......QUICK SORT......       \n\n");

    geraListaInversa(&ListaQuick100k);
    geraListaInversa(&ListaQuick1M);
    geraListaInversa(&ListaQuick10M);
    
    printf("___Lista de 100k___\n");
    start = clock();
    quickSort(&ListaQuick100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    quickSort(&ListaQuick1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    quickSort(&ListaQuick10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Insert sort..............................
    printf("            ......INSERT SORT......       \n\n");

    geraListaInversa(&ListaInsert100k);
    geraListaInversa(&ListaInsert1M);
    geraListaInversa(&ListaInsert10M);

    printf("___Lista de 100k___\n");
    start = clock();
    insertSort(&ListaInsert100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    insertSort(&ListaInsert1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    insertSort(&ListaInsert10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);
    


    //ordena lista de 100k, 1M e 10M por Selection sort..............................
    printf("            ......SELECTION SORT......       \n\n");

    geraListaInversa(&ListaSelection100k);
    geraListaInversa(&ListaSelection1M);
    geraListaInversa(&ListaSelection10M);

    printf("___Lista de 100k___\n");
    start = clock();
    selectionSort(&ListaSelection100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    selectionSort(&ListaSelection1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    selectionSort(&ListaSelection10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Merge sort..................................
    printf("            ......MERGE SORT......       \n\n");

    geraListaInversa(&ListaMerge100k);
    geraListaInversa(&ListaMerge1M);
    geraListaInversa(&ListaMerge10M);

    printf("___Lista de 100k___\n");
    start = clock();
    mergeSort(&ListaMerge100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    mergeSort(&ListaMerge1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    mergeSort(&ListaMerge10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Merge sort hibrido..........................
    printf("      ......MERGE SORT HIBRIDO......    \n\n");

    geraListaInversa(&ListaMergeHibrido100k);
    geraListaInversa(&ListaMergeHibrido1M);
    geraListaInversa(&ListaMergeHibrido10M);

    printf("___Lista de 100k___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 100k: %f segundos\n\n\n", tempoExecucao);

    printf("\n___Lista de 1M___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 1M: %f segundos\n\n\n", tempoExecucao);

    printf("\n___Lista de 10M___\n");
    start = clock();
    mergeSortHibrido(&ListaMergeHibrido10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ordena lista de 100k, 1M e 10M por Heap sort...................................
    printf("            ......HEAP SORT......       \n\n");

    geraListaInversa(&ListaHeap100k);
    geraListaInversa(&ListaHeap1M);
    geraListaInversa(&ListaHeap10M);

    printf("___Lista de 100k___\n");
    start = clock();
    HeapSort(&ListaHeap100k);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\n___Lista de 1M___\n");
    start = clock();
    HeapSort(&ListaHeap1M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\n___Lista de 10M___\n");
    start = clock();
    HeapSort(&ListaHeap10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;

}