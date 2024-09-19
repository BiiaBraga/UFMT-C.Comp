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
typedef struct adjacencia{
    int vertice;
    TIPOPESO peso;
    struct adjacencia *prox;
}ADJACENCIA;

//struct vertice
typedef struct vertice{
    /* dados serão armazenado aqui*/
    ADJACENCIA *cab;
}VERTICE;

//struct grafo
typedef struct grafo{
    int numVertices;
    int arestas;
    VERTICE *adj;
}GRAFO;

//struct PQNODE
typedef struct PQNODE{
    int vertice;
    int distance;
} PQNode;

//struct PriorityQueue 
typedef struct FilaPrioridade{
    PQNode* array;
    int tamanho;
    int capacidade;
} FilaPrioridade;

//---------FUNÇÕES--------------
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

    return g;
}

//Função que cria a adjacencia
ADJACENCIA *criaAdjacencia(int w, int peso){

    ADJACENCIA *tmp = (ADJACENCIA *) malloc (sizeof(ADJACENCIA));

    tmp->vertice = w;
    tmp->peso   = peso;
    tmp->prox   = NULL;

    return (tmp);
}

//Função que cria aresta
int criaAresta(GRAFO *g, int v, int w,TIPOPESO p){

    if(!g)
        return (false);
    if( (v<0) || (v >= g->numVertices))
        return (false);
    if( (w<0) || (w >= g->numVertices))
        return (false);

    ADJACENCIA *novo = criaAdjacencia(w,p);

    novo->prox = g->adj[v].cab;
    g->adj[v].cab = novo;

    return (true);

}

// Função para ler um arquivo de grafo e construir o grafo correspondente
GRAFO *lerArquivoDeGrafo(const char *nomeArquivo) {
    
    //abre arquivo
    FILE *arquivo = fopen(nomeArquivo, "r");
    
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

    GRAFO *grafo = criaGrafo(numVertices);
    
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

//função que imprime o grafo
void imprime(GRAFO *g){

    printf("Vertices: %d, Arestas: %d, \n", g->numVertices, g->arestas);

    for(int i=0; i< g->numVertices; i++)
    {
        printf("v%d: ",i);
        ADJACENCIA *ad = g->adj[i].cab;
        while(ad){

            printf("v%d(%d) ",ad->vertice,ad->peso);
            ad = ad->prox;
        }
        printf("\n");
    }
}

//função que cria uma fila de prioridade
FilaPrioridade* criaFilaPrioridade(int capacidade) {
    FilaPrioridade* fila = (FilaPrioridade*)malloc(sizeof(FilaPrioridade));
    fila->capacidade = capacidade;
    fila->tamanho = 0;
    fila->array = (PQNode*)malloc(sizeof(PQNode) * capacidade);
    return fila;
}

//funçào que troca dois elementos na fila de prioridade
void troca(PQNode* a, PQNode* b) {
    PQNode temp = *a;
    *a = *b;
    *b = temp;
}

// Função para manter a propriedade de heap mínimo na fila de prioridade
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

// Função que verifica se a fila de prioridade está vazia
int estaVazia(FilaPrioridade* fila) {
    return fila->tamanho == 0;
}

// Função para extrair o elemento mínimo da fila de prioridade
PQNode extraiMin(FilaPrioridade* fila, int* posicao, int* dist) {
    if (estaVazia(fila)) {
        PQNode noVazio = {-1, -1};
        return noVazio;
    }

    PQNode raiz = fila->array[0];
    PQNode ultimoNo = fila->array[fila->tamanho - 1];

    fila->array[0] = ultimoNo;
    posicao[raiz.vertice] = fila->tamanho - 1;
    posicao[ultimoNo.vertice] = 0;

    --fila->tamanho;
    minHeapify(fila, 0, posicao, dist);

    return raiz;
}

// Função para diminuir a chave de um elemento na fila de prioridade
void diminuiChave(FilaPrioridade* fila, int vertice, int novaDistancia, int* posicao, int* dist) {
    int indice = posicao[vertice];
    fila->array[indice].distance = novaDistancia;

    while (indice > 0 && dist[fila->array[indice].vertice] < dist[fila->array[(indice - 1) / 2].vertice]) {
        posicao[fila->array[indice].vertice] = (indice - 1) / 2;
        posicao[fila->array[(indice - 1) / 2].vertice] = indice;
        troca(&fila->array[indice], &fila->array[(indice - 1) / 2]);

        indice = (indice - 1) / 2;
    }
}

//algoritmo de dijkstra
void dijkstra(GRAFO* grafo, int origem, int* dist, int* pai) {
    int V = grafo->numVertices;

    FilaPrioridade* fila = criaFilaPrioridade(V);
    int* posicao = (int*)malloc(sizeof(int) * V);

    for (int v = 0; v < V; ++v) {
        dist[v] = INFINITY;
        pai[v] = -1;
        fila->array[v].vertice = v;
        fila->array[v].distance = dist[v];
        posicao[v] = v;
    }

    dist[origem] = 0;
    diminuiChave(fila, origem, dist[origem], posicao, dist);

    fila->tamanho = V;

    while (!estaVazia(fila)) {
        PQNode u = extraiMin(fila, posicao, dist);
        int uVertice = u.vertice;

        ADJACENCIA* adj = grafo->adj[uVertice].cab;
        while (adj != NULL) {
            int v = adj->vertice;
            if (dist[uVertice] != INFINITY && adj->peso + dist[uVertice] < dist[v]) {
                dist[v] = dist[uVertice] + adj->peso;
                pai[v] = uVertice;
                diminuiChave(fila, v, dist[v], posicao, dist);
            }
            adj = adj->prox;
        }
    }

    free(fila->array);
    free(fila);
    free(posicao);
}

//algoritmo de bellmanFord
int bellmanFord(GRAFO* grafo, int origem, int* dist, int* pai) {
    int V = grafo->numVertices;

    for (int v = 0; v < V; ++v) {
        dist[v] = INFINITY;
        pai[v] = -1;
    }

    dist[origem] = 0;

    for (int i = 1; i < V; ++i) {
        for (int u = 0; u < V; ++u) {
            ADJACENCIA* adj = grafo->adj[u].cab;
            while (adj != NULL) {
                int v = adj->vertice;
                int weight = adj->peso;
                if (dist[u] != INFINITY && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pai[v] = u;
                }
                adj = adj->prox;
            }
        }
    }

    //Verifica ciclos de peso negativo
    for (int u = 0; u < V; ++u) {
        ADJACENCIA* adj = grafo->adj[u].cab;
        while (adj != NULL) {
            int v = adj->vertice;
            int weight = adj->peso;
            if (dist[u] != INFINITY && dist[u] + weight < dist[v]) {
                return 0; // Ciclo de peso negativo detectado
            }
            adj = adj->prox;
        }
    }

    return 1; // Nenhum ciclo de peso negativo
}

int main() {

    const char *arquivoCAL = "CAL.txt";
    const char *arquivoNY = "NY.txt";
    const char *arquivoTESTE = "teste.txt";

    FILE *arquivoSaidaNY = fopen("saidaNY.txt", "w"); // Abre o arquivo de saída NY
    FILE *arquivoSaidaCAL = fopen("saidaCAL.txt", "w"); // Abre o arquivo de saída CAL

    if (arquivoSaidaNY == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }

    if (arquivoSaidaCAL == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }

    // Leia os arquivos de entrada e constroi os grafos
    //GRAFO *grafoCAL = lerArquivoDeGrafo(arquivoCAL);
    //GRAFO *grafoNY = lerArquivoDeGrafo(arquivoNY);
    GRAFO *grafoNY = lerArquivoDeGrafo(arquivoTESTE); //utilizando um arquivo teste para testar no meu pc ruim
    GRAFO *grafoCAL = lerArquivoDeGrafo(arquivoTESTE); //utilizando um arquivo teste para testar no meu pc ruim

    //imprime o grafo
    printf("A IMPRESSÃO DO GRAFO DE CAL EH: \n");
    imprime(grafoCAL);

    //imprime o grafo
    printf("A IMPRESSÃO DO GRAFO DE NY EH: \n");
    imprime(grafoNY);

    //-------------------- N Y ------------------------//

    // Mede o tempo de execução do algoritmo de Dijkstra
    clock_t startDijkstraNY, endDijkstraNY;
    double time_dijkstraNY;
    startDijkstraNY = clock();
    
    int origemNY = 0; // Defina o vértice de origem 
    int numVerticesNY = grafoNY->numVertices;
    
    int* distDijkstraNY = (int*)malloc(sizeof(int) * numVerticesNY);
    int* parentDijkstraNY = (int*)malloc(sizeof(int) * numVerticesNY);
    
    // Aplica Dijkstra
    dijkstra(grafoNY, origemNY, distDijkstraNY, parentDijkstraNY);

    endDijkstraNY = clock();
    time_dijkstraNY = ((double)(endDijkstraNY - startDijkstraNY)) / CLOCKS_PER_SEC;

    // Mede o tempo de execução do algoritmo de Bellman-Ford
    clock_t startBellmanFordNY, endBellmanFordNY;
    double time_bellmanfordNY;
    startBellmanFordNY = clock();

    int* distBellmanFordNY = (int*)malloc(sizeof(int) * numVerticesNY);
    int* parentBellmanFordNY = (int*)malloc(sizeof(int) * numVerticesNY);

    // Aplica Bellman-Ford e verifica ciclos de peso negativo
    int noNegativeCyclesNY = bellmanFord(grafoNY, origemNY, distBellmanFordNY, parentBellmanFordNY);

    endBellmanFordNY = clock();
    time_bellmanfordNY = ((double)(endBellmanFordNY - startBellmanFordNY)) / CLOCKS_PER_SEC;

    if (noNegativeCyclesNY) {

        // Escreva os resultados no arquivo de saída
        fprintf(arquivoSaidaNY, "Caminho mais curto usando Dijkstra:\n");
        for (int v = 0; v < numVerticesNY; ++v) {
            if (v != origemNY) {
                fprintf(arquivoSaidaNY, "Caminho de %d para %d (distância: %d): ", origemNY, v, distDijkstraNY[v]);
                int current = v;
                while (current != -1) {
                    fprintf(arquivoSaidaNY, "%d ", current);
                    current = parentDijkstraNY[current];
                }
                fprintf(arquivoSaidaNY, "\n");
            }
        }

        fprintf(arquivoSaidaNY, "\nCaminho mais curto usando Bellman-Ford:\n");
        for (int v = 0; v < numVerticesNY; ++v) {
            if (v != origemNY) {
                fprintf(arquivoSaidaNY, "Caminho de %d para %d (distância: %d): ", origemNY, v, distBellmanFordNY[v]);
                int current = v;
                while (current != -1) {
                    fprintf(arquivoSaidaNY, "%d ", current);
                    current = parentBellmanFordNY[current];
                }
                fprintf(arquivoSaidaNY, "\n");
            }
        }

        // Escreve o tempo de execução no arquivo de saída
        fprintf(arquivoSaidaNY, "\nTempo de execução do algoritmo de Dijkstra: %f segundos\n", time_dijkstraNY);
        fprintf(arquivoSaidaNY, "Tempo de execução do algoritmo de Bellman-Ford: %f segundos\n", time_bellmanfordNY);

        // Fecha o arquivo de saída
        fclose(arquivoSaidaNY);
    } else {
        printf("O grafo contém ciclos de peso negativo, Bellman-Ford não pode ser aplicado.\n");
    }

    // Libera a memória dos grafos e das distâncias
    free(distDijkstraNY);
    free(parentDijkstraNY);
    free(distBellmanFordNY);
    free(parentBellmanFordNY);

    printf("\n\nTempo de execução do algoritmo de Dijkstra para NY: %f segundos\n", time_dijkstraNY);
    printf("Tempo de execução do algoritmo de Bellman-Ford para NY: %f segundos\n", time_bellmanfordNY);

    printf("\nPROCESSO NY TERMINADO!\n");


    //-------------------- C A L ------------------------//


    // Mede o tempo de execução do algoritmo de Dijkstra
    clock_t startDijkstraCAL, endDijkstraCAL;
    double time_dijkstraCAL;
    startDijkstraCAL = clock();
    
    int origemCAL = 0; // Defina o vértice de origem 
    int numVerticesCAL = grafoCAL->numVertices;
    
    int* distDijkstraCAL = (int*)malloc(sizeof(int) * numVerticesCAL);
    int* parentDijkstraCAL = (int*)malloc(sizeof(int) * numVerticesCAL);
    
    // Aplica Dijkstra
    dijkstra(grafoCAL, origemCAL, distDijkstraCAL, parentDijkstraCAL);

    endDijkstraCAL = clock();
    time_dijkstraCAL = ((double)(endDijkstraCAL - startDijkstraCAL)) / CLOCKS_PER_SEC;

    // Mede o tempo de execução do algoritmo de Bellman-Ford
    clock_t startBellmanFordCAL, endBellmanFordCAL;
    double time_bellmanfordCAL;
    startBellmanFordCAL = clock();

    int* distBellmanFordCAL = (int*)malloc(sizeof(int) * numVerticesCAL);
    int* parentBellmanFordCAL = (int*)malloc(sizeof(int) * numVerticesCAL);

    // Aplica Bellman-Ford e verifica ciclos de peso negativo
    int noNegativeCyclesCAL = bellmanFord(grafoCAL, origemCAL, distBellmanFordCAL, parentBellmanFordCAL);

    endBellmanFordCAL = clock();
    time_bellmanfordCAL = ((double)(endBellmanFordCAL - startBellmanFordCAL)) / CLOCKS_PER_SEC;

    if (noNegativeCyclesCAL) {

        // Escreve os resultados no arquivo de saída
        fprintf(arquivoSaidaCAL, "Caminho mais curto usando Dijkstra:\n");
        for (int v = 0; v < numVerticesCAL; ++v) {
            if (v != origemCAL) {
                fprintf(arquivoSaidaCAL, "Caminho de %d para %d (distância: %d): ", origemCAL, v, distDijkstraCAL[v]);
                int current = v;
                while (current != -1) {
                    fprintf(arquivoSaidaCAL, "%d ", current);
                    current = parentDijkstraCAL[current];
                }
                fprintf(arquivoSaidaCAL, "\n");
            }
        }

        fprintf(arquivoSaidaCAL, "\nCaminho mais curto usando Bellman-Ford:\n");
        for (int v = 0; v < numVerticesCAL; ++v) {
            if (v != origemCAL) {
                fprintf(arquivoSaidaCAL, "Caminho de %d para %d (distância: %d): ", origemCAL, v, distBellmanFordCAL[v]);
                int current = v;
                while (current != -1) {
                    fprintf(arquivoSaidaCAL, "%d ", current);
                    current = parentBellmanFordCAL[current];
                }
                fprintf(arquivoSaidaCAL, "\n");
            }
        }

        // Escreve o tempo de execução no arquivo de saída
        fprintf(arquivoSaidaCAL, "\nTempo de execução do algoritmo de Dijkstra: %f segundos\n", time_dijkstraCAL);
        fprintf(arquivoSaidaCAL, "Tempo de execução do algoritmo de Bellman-Ford: %f segundos\n", time_bellmanfordCAL);

        // Fecha o arquivo de saída
        fclose(arquivoSaidaCAL);
    } else {
        printf("O grafo contém ciclos de peso negativo, Bellman-Ford não pode ser aplicado.\n");
    }

    // Libera a memória dos grafos e das distâncias
    free(distDijkstraCAL);
    free(parentDijkstraCAL);
    free(distBellmanFordCAL);
    free(parentBellmanFordCAL);

    printf("\n\nTempo de execução do algoritmo de Dijkstra para CAL: %f segundos\n", time_dijkstraCAL);
    printf("Tempo de execução do algoritmo de Bellman-Ford para CAL: %f segundos\n", time_bellmanfordCAL);

    printf("\nPROCESSO CAL TERMINADO!\n");

    return 0;
}