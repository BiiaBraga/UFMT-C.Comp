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
long long comparacoes = 0;
long long trocas = 0;

//prototipação de funções
void inicializaLista(Lista *lista1, int tamanho);
void insere_lista(Lista*, int valor);
void leArquivoEInsereNaLista(const char* nome_arquivo, Lista *lista1);
void imprime_lista_em_arquivo(Lista *lista1, const char *nome_arquivo);
void geraListaInversa(Lista *lista);

void insertSort(Lista*);
void selectionSort(Lista*);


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
    printf("Insert Sort: %lli comparações e %lli trocas.\n", comparacoes, trocas);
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
    printf("Selection Sort: %lli comparações e %lli trocas.\n", comparacoes, trocas);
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
    Lista ListaInsert10M;
    Lista ListaSelection10M;

    //inicializa as listas de 10M
    inicializaLista(&ListaInsert10M, 10000000);
    inicializaLista(&ListaInsert10M, 10000000);


    //ORDENANDO AS LISTA ALEATÓRIAS----------------------------------------------------------------
    printf("##--------------LISTA ALEATÓRIA--------------##\n\n\n");
    
    //ordena lista de 100k, 1M e 10M por Insert sort..............................
    printf("            ......INSERT SORT......       \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (INSERT)...\n\n");
    leArquivoEInsereNaLista("10M.txt", &ListaInsert10M);

    printf("\n\n___Lista de 10M___\n");
    start = clock();
    insertSort(&ListaInsert10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ORDENANDO AS LISTA ORDENADA----------------------------------------------------------------
    printf("\n\n\n##--------------LISTA ORDENADA--------------##\n\n\n"); //MELHOR CASO
    
    //ordena lista de 100k, 1M e 10M por Insert sort..............................
    printf("            ......INSERT SORT......       \n\n");

    printf("\n___Lista de 10M___\n");
    start = clock();
    insertSort(&ListaInsert10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ORDENANDO AS LISTA DESCRESCENTE------------------------------------------------------------
    printf("\n\n\n##--------------LISTA ORDENADA DESCRECENTEMENTE--------------##\n\n\n");

    //ordena lista de 100k, 1M e 10M por Insert sort..............................
    printf("            ......INSERT SORT......       \n\n");

    geraListaInversa(&ListaInsert10M);

    printf("\n___Lista de 10M___\n");
    start = clock();
    insertSort(&ListaInsert10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);


    //ORDENANDO AS LISTA ALEATÓRIAS----------------------------------------------------------------
    printf("##--------------LISTA ALEATÓRIA--------------##\n\n\n");

    //ordena lista de 100k, 1M e 10M por Selection sort..............................
    printf("            ......SELECTION SORT......       \n\n");

    //insere os valores do arquivo na lista
    printf("Inserindo valores nas listas (SELECTION)...\n\n");
    leArquivoEInsereNaLista("10M.txt", &ListaSelection10M);

    printf("\n___Lista de 10M___\n");
    start = clock();
    selectionSort(&ListaSelection10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);

    //ORDENANDO AS LISTA DESCRESCENTE------------------------------------------------------------
    printf("\n\n\n##--------------LISTA ORDENADA DESCRECENTEMENTE--------------##\n\n\n");

    //ordena lista de 100k, 1M e 10M por Selection sort..............................
    printf("            ......SELECTION SORT......       \n\n");

    printf("\n___Lista de 10M___\n");
    start = clock();
    selectionSort(&ListaSelection10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);
    
     //ORDENANDO AS LISTA DESCRESCENTE------------------------------------------------------------
    printf("\n\n\n##--------------LISTA ORDENADA DESCRECENTEMENTE--------------##\n\n\n");

    //ordena lista de 100k, 1M e 10M por Selection sort..............................
    printf("            ......SELECTION SORT......       \n\n");

    geraListaInversa(&ListaSelection10M);

    printf("\n___Lista de 10M___\n");
    start = clock();
    selectionSort(&ListaSelection10M);
    end = clock();
    tempoExecucao =  ((double)(end - start)) / CLOCKS_PER_SEC;;
    printf("Tempo de execução da lista de 10M: %f segundos\n\n\n", tempoExecucao);


}