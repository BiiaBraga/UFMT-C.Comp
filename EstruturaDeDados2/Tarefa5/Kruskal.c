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

    printf("\n\nO Grafo do arquivo %s foi iniciado!\n", nomeArquivo);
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

// Algoritmo de Kruskal
int encontraArvoreGeradoraMinimaKruskal(GRAFO* grafo) {
    
    int numVertices = grafo->numVertices;
    int numArestas = grafo->arestas;
    ARESTA* arestas = grafo->arestasLista;
    CONJUNTO* conjuntos = (CONJUNTO*)malloc(numVertices * sizeof(CONJUNTO));
    int custoTotal = 0;

    // Ordena as arestas por peso
    qsort(arestas, numArestas, sizeof(ARESTA), comparaArestas);

    // Inicializa conjuntos disjuntos
    for (int i = 0; i < numVertices; i++) {
        conjuntos[i].pai = i;
        conjuntos[i].rank = 0;
    }

    printf("\n\nÁrvore Geradora Mínima (Kruskal):\n");

    int arestasNaArvore = 0;
    int i = 0;

    while (arestasNaArvore < numVertices - 1 && i < numArestas) {
        int origem = arestas[i].origem;
        int destino = arestas[i].destino;

        int raizOrigem = origem;
        int raizDestino = destino;

        while (raizOrigem != conjuntos[raizOrigem].pai) {
            raizOrigem = conjuntos[raizOrigem].pai;
        }

        while (raizDestino != conjuntos[raizDestino].pai) {
            raizDestino = conjuntos[raizDestino].pai;
        }

        if (raizOrigem != raizDestino) {
            // Adiciona a aresta à árvore geradora mínima
            printf("Aresta: (%d, %d) - Peso: %d\n", origem, destino, arestas[i].peso);
            custoTotal = custoTotal + arestas[i].peso;
            arestasNaArvore++;

            // Realiza a união dos conjuntos
            if (conjuntos[raizOrigem].rank < conjuntos[raizDestino].rank) {
                conjuntos[raizOrigem].pai = raizDestino;
            } else if (conjuntos[raizOrigem].rank > conjuntos[raizDestino].rank) {
                conjuntos[raizDestino].pai = raizOrigem;
            } else {
                conjuntos[raizDestino].pai = raizOrigem;
                conjuntos[raizOrigem].rank++;
            }
        }

        i++;
    }

    free(conjuntos);

    return custoTotal;
}

int main() {

    clock_t inicio, fim;
    double tempoKruskal;
    int custoTotal = 0;

    //const char *arquivoCAL = "CAL.txt";
    //const char *arquivoNY = "NY.txt";
    const char *arquivoTESTE = "exemploAula.txt";

    FILE *arquivoSaidaNY = fopen("saidaNYkruskal.txt", "w"); // Abre o arquivo de saída NY
    FILE *arquivoSaidaCAL = fopen("saidaCALkruskal.txt", "w"); // Abre o arquivo de saída CAL
    FILE *arquivoSaidaTESTE = fopen("saidaAulaKruskal.txt", "w"); // Abre o arquivo de saída teste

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
    //GRAFO *grafoCAL = lerArquivoDeGrafo(arquivoCAL);
    //GRAFO *grafoNY = lerArquivoDeGrafo(arquivoNY);
    GRAFO* grafoTESTE = lerArquivoDeGrafo("exemploAula.txt");  //utilizando um arquivo teste para testar no meu pc ruim

    //imprime o grafo
    //printf("A IMPRESSÃO DO GRAFO DE CAL EH: \n");
    //imprime(grafoCAL);

    //imprime o grafo
    //printf("A IMPRESSÃO DO GRAFO DE NY EH: \n");
    //imprime(grafoNY);

    //imprime o grafo teste
    printf("\nA IMPRESSÃO DO GRAFO DA AULA EH: \n\n");
    imprime(grafoTESTE);

    //-------------------- TESTE------------------------//
    printf("\n\n-----GRAFO TESTE-----\n");

    inicio = clock();
    custoTotal = encontraArvoreGeradoraMinimaKruskal(grafoTESTE);
    fim = clock();
    tempoKruskal = (double)(fim - inicio) / CLOCKS_PER_SEC;

    fprintf(arquivoSaidaTESTE, "------------TESTE-----------\n");
    fprintf(arquivoSaidaTESTE, "\nTempo para Kruskal: %lf segundos\n", tempoKruskal);
    printf("\nTempo para Kruskal: %lf segundos\n", tempoKruskal);

    fprintf(arquivoSaidaTESTE, "Custo total da árvore geradora mínima: %d\n\n", custoTotal);
    printf("Custo total da árvore geradora mínima: %d\n\n", custoTotal);

    //-------------------- N Y ------------------------//
    //printf("\n-----GRAFO NY-----\n");

    //inicio = clock();
    //custoTotal = encontraArvoreGeradoraMinimaKruskal(grafoNY);
    //fim = clock();
    //tempoKruskal = (double)(fim - inicio) / CLOCKS_PER_SEC;

    //fprintf(arquivoSaidaNY, "------------N Y-----------\n");
    //fprintf(arquivoSaidaNY, "\nTempo para Kruskal: %lf segundos\n\n", tempoKruskal);
    //printf("\nTempo para Kruskal: %lf segundos\n\n", tempoKruskal);

    //fprintf(arquivoSaidaNY, "Custo total da árvore geradora mínima: %d\n", custoTotal);
    //printf("Custo total da árvore geradora mínima: %d\n", custoTotal);


    //-------------------- C A L ------------------------//
    //printf("\n\n-----GRAFO CAL-----\n");

    //inicio = clock();
    //custoTotal = encontraArvoreGeradoraMinimaKruskal(grafoCAL);
    //fim = clock();
    //tempoKruskal = (double)(fim - inicio) / CLOCKS_PER_SEC;

    //fprintf(arquivoSaidaCAL, "------------ C A L-----------\n");
    //fprintf(arquivoSaidaCAL, "\nTempo para Kruskal: %lf segundos\n\n", tempoKruskal);
    //printf("\nTempo para Kruskal: %lf segundos\n\n", tempoKruskal);

    //fprintf(arquivoSaidaCAL, "Custo total da árvore geradora mínima: %d\n", custoTotal);
    //printf("Custo total da árvore geradora mínima: %d\n", custoTotal);

    //---------------------------------------------------//
    // Fechar os arquivos de saída
    fclose(arquivoSaidaNY);
    fclose(arquivoSaidaCAL);
    fclose(arquivoSaidaTESTE);
 
    return 0;
}
