#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct tipo_lista {
    int *lista;
    int capacidade;
    int cont;
};
typedef struct tipo_lista Lista;

long int QtdTrocasMerge = 0;

// Prototipação de funções
void inicializaLista(Lista*, int);
void insere_lista(Lista*, int);
void le_arquivo(const char*, Lista*);

double insertSort(int*, int, unsigned long int*);
double mergeSort(int*, int, unsigned long int*);
void mergeSortRecursivo(int*, int, unsigned long int*);
double hybridSort(int*, int, int, unsigned long int*);

// Inicializa a Lista 
void inicializaLista(Lista *lista1, int tamanho) {
    lista1->capacidade = tamanho;
    lista1->cont = 0;
    lista1->lista = (int*) malloc(sizeof(int) * tamanho);
}

// Insere Lista
void insere_lista(Lista *lista1, int valor) {
    if (lista1->cont < lista1->capacidade) {
        lista1->lista[lista1->cont++] = valor;
    } else {
        printf("[ATENCAO] lista estah cheia. Nenhum valor serah inserido.\n");
    }
}

// Le os valores do arquivo e chama função insere_lista
void le_arquivo(const char *path, Lista *lista1) {
    FILE* file = fopen(path, "r");
    int i = -1;

    if (file == NULL) {
        return;
    }

    fscanf(file, "%d", &i);

    while (!feof(file)) { 
        insere_lista(lista1, i);
        fscanf(file, "%d", &i);
    }

    fclose(file);
}

// Método insertSort 
double insertSort(int *array, int size, unsigned long int *comparisonCounter) {
    
    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();

    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
            (*comparisonCounter)++;
        }
        array[j + 1] = key;
    }

    clock_t end = clock();
 
    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;

    return time_spent;
}

// Método mergeSort
double mergeSort(int *array, int size, unsigned long int *comparisonCounter) {
    
    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();

    mergeSortRecursivo(array, size, comparisonCounter);

    clock_t end = clock();

    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;

    return time_spent;
}

void mergeSortRecursivo(int *array, int size, unsigned long int *comparisonCounter) {
    if (size <= 1) return;

    int mid = size / 2;
    mergeSortRecursivo(array, mid, comparisonCounter);
    mergeSortRecursivo(array + mid, size - mid, comparisonCounter);

    int *temp = (int*) malloc(sizeof(int) * size);
    int i = 0, j = mid, k = 0;

    while (i < mid && j < size) {
        (*comparisonCounter)++;
        if (array[i] <= array[j]) {
            temp[k++] = array[i++];
        } else {
            temp[k++] = array[j++];
        }
    }

    while (i < mid) {
        temp[k++] = array[i++];
    }

    while (j < size) {
        temp[k++] = array[j++];
    }

    for (i = 0; i < size; i++) {
        array[i] = temp[i];
    }

    free(temp);
}

// Método hybridSort
double hybridSort(int *array, int size, int threshold, unsigned long int *comparisonCounter) {

    // para armazenar o tempo de execução do código
    double time_spent = 0.0;
    clock_t begin = clock();

    if (size <= threshold) {
        insertSort(array, size, comparisonCounter);
    } else {
        mergeSort(array, size, comparisonCounter);
    }

    clock_t end = clock();

    // calcula o tempo decorrido encontrando a diferença (end - begin) e
    // dividindo a diferença por CLOCKS_PER_SEC para converter em segundos
    time_spent += (double)(end - begin) / CLOCKS_PER_SEC;

    return time_spent;

}

int main() {

    //_____cria 9 listas_____//
    //listas com 100.000
    Lista lista1;
    inicializaLista(&lista1, 100000);
    Lista lista2;
    inicializaLista(&lista2, 100000);
    Lista lista3;
    inicializaLista(&lista3, 100000);

    //lista com 1.000.000
    Lista lista4;
    inicializaLista(&lista4, 1000000);
    Lista lista5;
    inicializaLista(&lista5, 1000000);
    Lista lista6;
    inicializaLista(&lista6, 1000000);

    //lista com 100.000.000
    Lista lista7;
    inicializaLista(&lista7, 10000000);
    Lista lista8;
    inicializaLista(&lista8, 10000000);
    Lista lista9;
    inicializaLista(&lista9, 10000000);

    //____le os arquivos e insere nas listas____//
    //arquivos com 100.000
    le_arquivo("100k.txt", &lista1);
    le_arquivo("100k.txt", &lista2);
    le_arquivo("100k.txt", &lista3);

    //arquivos com 1.000.000
    le_arquivo("1M.txt", &lista4);
    le_arquivo("1M.txt", &lista5);
    le_arquivo("1M.txt", &lista6);

    //arquivos com 10.000.000
    le_arquivo("10M.txt", &lista7);
    le_arquivo("10M.txt", &lista8);
    le_arquivo("10M.txt", &lista9);

    // Contadores de comparações
    unsigned long int comparisonCounterInsert = 0;
    unsigned long int comparisonCounterMerge = 0;
    unsigned long int comparisonCounterHybrid = 0;

    // Time
    double time_spent = 0.0;

    // Ordenação usando Insert Sort-----------------------------------------------------
    printf("------------INSERT SORT-----------\n");
    printf("_____100k_____\n");
    time_spent = insertSort(lista1.lista, lista1.cont, &comparisonCounterInsert);
    printf("Comparacoes: %lu\n", comparisonCounterInsert);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

    comparisonCounterInsert = 0; // Resetando contador
    
    printf("_____1M_____\n");
    time_spent = insertSort(lista4.lista, lista4.cont, &comparisonCounterInsert);
    printf("Comparacoes: %lu\n", comparisonCounterInsert);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

    comparisonCounterInsert = 0; // Resetando contador
    printf("_____10M_____\n");
    time_spent = insertSort(lista7.lista, lista7.cont, &comparisonCounterInsert);
    printf("Comparacoes: %lu\n", comparisonCounterInsert);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);
    


    // Ordenação usando Merge Sort--------------------------------------------------------
    printf("------------MERGE SORT-----------\n");
    printf("_____100k_____\n");
    time_spent = mergeSort(lista2.lista, lista2.cont, &comparisonCounterMerge);
    printf("Comparacoes: %lu\n", comparisonCounterMerge);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

    comparisonCounterMerge = 0; // Resetando contador
    printf("_____1M_____\n");
    time_spent = mergeSort(lista5.lista, lista5.cont, &comparisonCounterMerge);
    printf("Comparacoes: %lu\n", comparisonCounterMerge);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

    comparisonCounterMerge = 0; // Resetando contador
    printf("_____10M_____\n");
    time_spent = mergeSort(lista8.lista, lista8.cont, &comparisonCounterMerge);
    printf("Comparacoes: %lu\n", comparisonCounterMerge);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);



    // Ordenação usando Hybrid Sort----------------------------------------------------------
    printf("------------HYBRID SORT-----------\n");
    printf("_____100k_____\n");
    time_spent = hybridSort(lista3.lista, lista3.cont, 10, &comparisonCounterHybrid);
    printf("Comparacoes: %lu\n", comparisonCounterHybrid);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

    comparisonCounterHybrid = 0; // Resetando contador
    printf("_____1M_____\n");
    time_spent = hybridSort(lista6.lista, lista6.cont, 10, &comparisonCounterHybrid);
    printf("Comparacoes: %lu\n", comparisonCounterHybrid);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

    comparisonCounterHybrid = 0; // Resetando contador
    printf("_____10M_____\n");
    time_spent = hybridSort(lista9.lista, lista9.cont, 10, &comparisonCounterHybrid);
    printf("Comparacoes: %lu\n", comparisonCounterHybrid);
    printf("A ordenação dessa lista demorou %f em segundos\n\n", time_spent);

    
    return 0;
}
