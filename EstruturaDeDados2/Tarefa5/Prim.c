//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

//constante
#define MAX_LINE_LENGTH 1024
#define true 1
#define false 0
#define INFINITY INT_MAX

typedef int bool;
typedef int TIPOPESO;

//--------STRUCTS----------
//struct adjacencia
typedef struct adjacencia {
    int vertice;
    TIPOPESO peso;
    struct adjacencia *prox;
} ADJACENCIA;

//struct vertice
typedef struct vertice {
    ADJACENCIA *cab;
} VERTICE;

//struct aresta
typedef struct {
    int origem, destino;
    TIPOPESO peso;
} ARESTA;

//struct grafo
typedef struct grafo {
    int numVertices;
    int arestas;
    VERTICE *adj;
    ARESTA *arestasLista;  
} GRAFO;

//struct PQNODE
typedef struct PQNODE {
    int vertice;
    int distance;
} PQNode;

//struct PriorityQueue 
typedef struct FilaPrioridade {
    PQNode* array;
    int tamanho;
    int capacidade;
} FilaPrioridade;

//struct conjunto
typedef struct {
    int pai;
    int rank;
} CONJUNTO;

//---------FUNÇÕES-------------
// Função que cria o grafo
GRAFO *criaGrafo(int numVertices){
    
    //aloca memória do grafo
    GRAFO *g = (GRAFO *) malloc (sizeof(GRAFO));

    if (g == NULL) {
        perror("Erro ao alocar memória para o grafo");
        exit(1);
    }

    g->numVertices = numVertices;
    g->arestas = 0;
    g->adj = (VERTICE *) malloc (numVertices*sizeof(VERTICE));

    for(int i =0; i < numVertices; i++)
        g->adj[i].cab = NULL;

    // Aloca memória para a lista de arestas
    g->arestasLista = (ARESTA*)malloc(sizeof(ARESTA) * (numVertices * (numVertices - 1)) / 2);

    return g;
}

// Função que cria a adjacência
ADJACENCIA* criaAdjacencia(int w, int peso) {
    
    ADJACENCIA* tmp = (ADJACENCIA*)malloc(sizeof(ADJACENCIA));

    tmp->vertice = w;
    tmp->peso = peso;
    tmp->prox = NULL;

    return (tmp);
}

// Função que cria aresta
int criaAresta(GRAFO* g, int v, int w, TIPOPESO p) {
    
    if (!g)
        return (false);
    if ((v < 0) || (v >= g->numVertices))
        return (false);
    if ((w < 0) || (w >= g->numVertices))
        return (false);

    ADJACENCIA* novo = criaAdjacencia(w, p);

    novo->prox = g->adj[v].cab;
    g->adj[v].cab = novo;

    // Adiciona a aresta à lista de arestas
    g->arestasLista[g->arestas].origem = v;
    g->arestasLista[g->arestas].destino = w;
    g->arestasLista[g->arestas].peso = p;
    g->arestas++;

    return (true);
}

// Função para ler um arquivo de grafo e construir o grafo correspondente
GRAFO* lerArquivoDeGrafo(const char* nomeArquivo) {
    FILE* arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo");
        exit(1);
    }

    char linha[MAX_LINE_LENGTH];
    int numVertices = 0;

    // Determine o número de vértices no arquivo
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (linha[0] == 'p') {
            sscanf(linha, "p sp %d", &numVertices);
            break;
        }
    }

    GRAFO* grafo = criaGrafo(numVertices);

    int v, w;
    TIPOPESO p;

    while (fgets(linha, sizeof(linha), arquivo)) {
        if (sscanf(linha, "a %d %d %d", &v, &w, &p) == 3) {
            criaAresta(grafo, v, w, p);
        }
    }

    fclose(arquivo);

    printf("O Grafo do arquivo %s foi iniciado!\n", nomeArquivo);
    return grafo;
}

void imprime(GRAFO* g) {
    printf("Vertices: %d, Arestas: %d, \n", g->numVertices, g->arestas);

    for (int i = 0; i < g->numVertices; i++) {
        printf("v%d: ", i);
        ADJACENCIA* ad = g->adj[i].cab;
        while (ad) {

            printf("v%d(%d) ", ad->vertice, ad->peso);
            ad = ad->prox;
        }
        printf("\n");
    }
}

FilaPrioridade* criaFilaPrioridade(int capacidade) {
    FilaPrioridade* fila = (FilaPrioridade*)malloc(sizeof(FilaPrioridade));
    fila->capacidade = capacidade;
    fila->tamanho = 0;
    fila->array = (PQNode*)malloc(sizeof(PQNode) * capacidade);
    return fila;
}

void troca(PQNode* a, PQNode* b) {
    PQNode temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(FilaPrioridade* fila, int indice, int* posicao, int* dist) {
    int menor = indice;
    int esq = 2 * indice + 1;
    int dir = 2 * indice + 2;

    if (esq < fila->tamanho && dist[fila->array[esq].vertice] < dist[fila->array[menor].vertice])
        menor = esq;

    if (dir < fila->tamanho && dist[fila->array[dir].vertice] < dist[fila->array[menor].vertice])
        menor = dir;

    if (menor != indice) {
        posicao[fila->array[indice].vertice] = menor;
        posicao[fila->array[menor].vertice] = indice;
        troca(&fila->array[indice], &fila->array[menor]);
        minHeapify(fila, menor, posicao, dist);
    }
}

int estaVazia(FilaPrioridade* fila) {
    return (fila->tamanho == 0);
}

PQNode extraiMinimo(FilaPrioridade* fila, int* posicao, int* dist) {
    if (estaVazia(fila))
        exit(1);

    PQNode minimo = fila->array[0];
    PQNode ultimo = fila->array[fila->tamanho - 1];
    fila->tamanho--;
    fila->array[0] = ultimo;
    posicao[minimo.vertice] = fila->tamanho;
    posicao[ultimo.vertice] = 0;
    minHeapify(fila, 0, posicao, dist);

    return minimo;
}

void diminuiChave(FilaPrioridade* fila, int vertice, int novaDistancia, int* posicao, int* dist) {
    int indice = posicao[vertice];
    fila->array[indice].distance = novaDistancia;

    while (indice && fila->array[indice].distance < fila->array[(indice - 1) / 2].distance) {
        posicao[fila->array[indice].vertice] = (indice - 1) / 2;
        posicao[fila->array[(indice - 1) / 2].vertice] = indice;
        troca(&fila->array[indice], &fila->array[(indice - 1) / 2]);
        indice = (indice - 1) / 2;
    }
}

// Funções auxiliares para ordenação de arestas
int comparaArestas(const void *a, const void *b) {
    return ((ARESTA*)a)->peso - ((ARESTA*)b)->peso;
}

// Algoritmo de Prim
int encontraArvoreGeradoraMinimaPrim(GRAFO* grafo) {
    int numVertices = grafo->numVertices;
    int* pai = (int*)malloc(numVertices * sizeof(int));
    int* chave = (int*)malloc(numVertices * sizeof(int));
    bool* naArvore = (bool*)malloc(numVertices * sizeof(bool));

    for (int i = 0; i < numVertices; i++) {
        chave[i] = INFINITY;
        naArvore[i] = false;
    }

    chave[0] = 0;
    pai[0] = -1;

    int u;

    for (int i = 0; i < numVertices; i++) {
        u = -1;
        for (int v = 0; v < numVertices; v++) {
            if (!naArvore[v] && (u == -1 || chave[v] < chave[u]))
                u = v;
        }

        naArvore[u] = true;

        ADJACENCIA* adj = grafo->adj[u].cab;
        while (adj) {
            int v = adj->vertice;
            int peso = adj->peso;
            if (!naArvore[v] && peso < chave[v]) {
                pai[v] = u;
                chave[v] = peso;                            
            }
            adj = adj->prox;
        }
    }

    GRAFO* arvoreMinima = criaGrafo(numVertices);

    for (int i = 1; i < numVertices; i++) {
        criaAresta(arvoreMinima, pai[i], i, chave[i]);
    }

    int custoTotal = 0;
    
    for (int i = 0; i < arvoreMinima->numVertices; i++) {
        ADJACENCIA* adj = arvoreMinima->adj[i].cab;
        while (adj) {
            printf("(%d, %d - Peso: %d)\n", i, adj->vertice, adj->peso);
            custoTotal += adj->peso;
            adj = adj->prox;
        }
    }

    free(pai);
    free(chave);
    free(naArvore);

    return custoTotal;
}

int main() {

    clock_t inicio, fim;
    double tempoPrim;
    int custoTotal = 0;

    const char *arquivoCAL = "CAL.txt";
    const char *arquivoNY = "NY.txt";
    //const char *arquivoTESTE = "exemploAula.txt";

    FILE *arquivoSaidaNY = fopen("saidaNYprim.txt", "w"); // Abre o arquivo de saída NY
    FILE *arquivoSaidaCAL = fopen("saidaCALprim.txt", "w"); // Abre o arquivo de saída CAL
    FILE *arquivoSaidaTESTE = fopen("saidaAulaprim.txt", "w"); // Abre o arquivo de saída teste

    if (arquivoSaidaNY == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }

    if (arquivoSaidaCAL == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }
    
    if (arquivoSaidaTESTE == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }

     // Leia os arquivos de entrada e constroi os grafos
    GRAFO *grafoCAL = lerArquivoDeGrafo(arquivoCAL);
    GRAFO *grafoNY = lerArquivoDeGrafo(arquivoNY);
    //GRAFO* grafoTESTE = lerArquivoDeGrafo("exemploAula.txt");  //utilizando um arquivo teste para testar no meu pc ruim

    //imprime o grafo
    //printf("A IMPRESSÃO DO GRAFO DE CAL EH: \n");
    //imprime(grafoCAL);

    //imprime o grafo
    //printf("A IMPRESSÃO DO GRAFO DE NY EH: \n");
    //imprime(grafoNY);

    //imprime o grafo teste
    //printf("A IMPRESSÃO DO GRAFO DA AULA EH: \n");
    //imprime(grafoTESTE);

    //-------------------- TESTE------------------------//
    /*printf("\n\n-----GRAFO TESTE-----\n");

    inicio = clock();
    custoTotal = encontraArvoreGeradoraMinimaPrim(grafoTESTE);
    fim = clock();
    tempoPrim = (double)(fim - inicio) / CLOCKS_PER_SEC;

    fprintf(arquivoSaidaTESTE, "------------TESTE-----------\n");
    fprintf(arquivoSaidaTESTE, "\nTempo para Prim: %lf segundos\n", tempoPrim);
    printf("\nTempo para Prim: %lf segundos\n", tempoPrim);

    fprintf(arquivoSaidaTESTE, "Custo total da árvore geradora mínima: %d\n\n", custoTotal);
    printf("Custo total da árvore geradora mínima: %d\n\n", custoTotal);

    */
    //-------------------- N Y ------------------------//
    printf("\n\n-----GRAFO NY-----\n");

    inicio = clock();
    custoTotal = encontraArvoreGeradoraMinimaPrim(grafoNY);
    fim = clock();
    tempoPrim = (double)(fim - inicio) / CLOCKS_PER_SEC;

    fprintf(arquivoSaidaTESTE, "------------ N Y -----------\n");
    fprintf(arquivoSaidaTESTE, "\nTempo para Prim: %lf segundos\n", tempoPrim);
    printf("\nTempo para Prim: %lf segundos\n", tempoPrim);

    fprintf(arquivoSaidaTESTE, "Custo total da árvore geradora mínima: %d\n\n", custoTotal);
    printf("Custo total da árvore geradora mínima: %d\n\n", custoTotal);

    //-------------------- C A L ------------------------//
    printf("\n\n-----GRAFO CAL-----\n");

    inicio = clock();
    custoTotal = encontraArvoreGeradoraMinimaPrim(grafoCAL);
    fim = clock();
    tempoPrim = (double)(fim - inicio) / CLOCKS_PER_SEC;

    fprintf(arquivoSaidaTESTE, "------------ C A L -----------\n");
    fprintf(arquivoSaidaTESTE, "\nTempo para Prim: %lf segundos\n", tempoPrim);
    printf("\nTempo para Prim: %lf segundos\n", tempoPrim);

    fprintf(arquivoSaidaTESTE, "Custo total da árvore geradora mínima: %d\n\n", custoTotal);
    printf("Custo total da árvore geradora mínima: %d\n\n", custoTotal);

    return 0;
}
