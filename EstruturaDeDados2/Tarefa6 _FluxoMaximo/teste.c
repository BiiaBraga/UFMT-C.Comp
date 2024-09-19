#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>
#include <time.h>

#define INF INT_MAX

typedef int TipoPeso;

typedef struct NoAdjacencia {
    int vertice;
    TipoPeso peso;
    struct NoAdjacencia *proximo;
} NoAdjacencia;

typedef struct Vertice {
    NoAdjacencia *cabeca;
} Vertice;

typedef struct Grafo {
    int numVertices;
    int numArestas;
    Vertice *listaAdjacencia;
} Grafo;

// Protótipos de funções
Grafo *criarGrafo(int numVertices);
NoAdjacencia *criarNoAdjacencia(int vertice, TipoPeso peso);
NoAdjacencia *encontrarAresta(Grafo *grafo, int u, int v);
int fordFulkerson(Grafo *grafo, int origem, int sumidouro);
void liberarGrafo(Grafo *grafo);
bool adicionarAresta(Grafo *grafo, int verticeOrigem, int verticeDestino, TipoPeso peso);
void imprimirGrafo(Grafo *grafo);
void imprimirListaAdjacencia(NoAdjacencia *no);
bool lerGrafo(Grafo **grafo, FILE *arquivo);
bool encontrarDetalhesDoGrafo(FILE *arquivo, int *numVertices, int *numArestas);
bool addArestas(FILE *arquivo, Grafo *grafo);
void escreverArquivoSaida(char *nomeArquivoSaida, int fluxoMaximo, double tempoExecucao, Grafo *grafo);
int min(int a, int b);
NoAdjacencia *encontrarAresta(Grafo *grafo, int u, int v);
int fordFulkerson(Grafo *grafo, int origem, int sumidouro);
void liberarGrafo(Grafo *grafo);
bool lerGrafo(Grafo **grafo, FILE *arquivo);
void escreverArquivoSaida(char *nomeArquivoSaida, int fluxoMaximo, double tempoExecucao, Grafo *grafo);

Grafo *criarGrafo(int numVertices) {
    Grafo *grafo = (Grafo *)malloc(sizeof(Grafo));
    if (!grafo) {
        perror("[Erro] falha ao alocar memória para o grafo.\n");
        exit(EXIT_FAILURE);
    }

    grafo->numVertices = numVertices;
    grafo->numArestas = 0;
    grafo->listaAdjacencia = (Vertice *)malloc(numVertices * sizeof(Vertice));
    if (!grafo->listaAdjacencia) {
        free(grafo);
        perror("Erro ao alocar memória para os vértices do grafo.\n");
        exit(EXIT_FAILURE);
    }

    // Inicialize as listas de adjacência de todos os vértices
    for (int i = 0; i < numVertices; i++) {
        grafo->listaAdjacencia[i].cabeca = NULL;
    }

    return grafo;
}

NoAdjacencia *criarNoAdjacencia(int vertice, TipoPeso peso) {
    NoAdjacencia *no = (NoAdjacencia *)malloc(sizeof(NoAdjacencia));
    if (!no) {
        perror("[Erro] falha ao criar nó de adjacência.\n");
        exit(EXIT_FAILURE);
    }

    no->vertice = vertice;
    no->peso = peso;
    no->proximo = NULL;

    return no;
}

bool adicionarAresta(Grafo *grafo, int verticeOrigem, int verticeDestino, TipoPeso peso) {
    if (!grafo || verticeDestino < 0 || verticeDestino >= grafo->numVertices || verticeOrigem < 0 || verticeOrigem >= grafo->numVertices)
        return false;

    NoAdjacencia *novoNo = criarNoAdjacencia(verticeDestino, peso);
    NoAdjacencia *anterior = NULL;
    NoAdjacencia *atual = grafo->listaAdjacencia[verticeOrigem].cabeca;

    while (atual && atual->vertice < verticeDestino) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (anterior)
        anterior->proximo = novoNo;
    grafo->listaAdjacencia[verticeOrigem].cabeca = novoNo;

    novoNo->proximo = atual;
    grafo->numArestas++;

    return true;
}

void imprimirGrafo(Grafo *grafo) {
    printf("Vértices: %d. Arestas: %d.\n", grafo->numVertices, grafo->numArestas);
    for (int i = 0; i < grafo->numVertices; i++) {
        printf("v%d: ", i);
        imprimirListaAdjacencia(grafo->listaAdjacencia[i].cabeca);
        printf("\n");
    }
}

void imprimirListaAdjacencia(NoAdjacencia *no) {
    while (no) {
        printf("v%d(%d) ", no->vertice, no->peso);
        no = no->proximo;
    }
}

bool lerGrafo(Grafo **grafo, FILE *arquivo) {
    int numVertices, numArestas;
    char linha[128];

    if (!encontrarDetalhesDoGrafo(arquivo, &numVertices, &numArestas)) {
        return false;
    }

    *grafo = criarGrafo(numVertices);

    if (!addArestas(arquivo, *grafo)) {
        return false;
    }

    return true;
}

bool encontrarDetalhesDoGrafo(FILE *arquivo, int *numVertices, int *numArestas) {
    char linha[128];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (linha[0] == 'p') {
            if (sscanf(linha, "p max %d %d", numVertices, numArestas) == 2) {
                return true;
            }
        }
    }

    return false;
}

bool addArestas(FILE *arquivo, Grafo *grafo) {
    char linha[128];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (linha[0] == 'a') {
            int u, v;
            TipoPeso peso;
            if (sscanf(linha, "a %d %d %d", &u, &v, &peso) == 3) {
                if (!adicionarAresta(grafo, u - 1, v - 1, peso)) {
                    return false;
                }
            }
        }
    }

    return true;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

void escreverArquivoSaida(char *nomeArquivoSaida, int fluxoMaximo, double tempoExecucao, Grafo *grafo) {
    FILE *arquivoSaida = fopen(nomeArquivoSaida, "a");

    if (!arquivoSaida) {
        printf("Erro ao abrir o arquivo de saída.\n");
        return;
    }

    // Adicione uma quebra de linha se o arquivo já contiver dados
    if (ftell(arquivoSaida) > 0)
        fprintf(arquivoSaida, "\n\n");

    fprintf(arquivoSaida, "Fluxo Máximo: %d\n", fluxoMaximo);
    fprintf(arquivoSaida, "Tempo total de execução: %f segundos\n\n", tempoExecucao);

    fprintf(arquivoSaida, "Configuração do grafo com valores de folga:\n");
    for (int i = 0; i < grafo->numVertices; i++) {
        fprintf(arquivoSaida, "v%d: ", i);
        NoAdjacencia *noAdjacente = grafo->listaAdjacencia[i].cabeca;
        while (noAdjacente) {
            // Use o valor de fluxoMaximo como valor de folga
            fprintf(arquivoSaida, "v%d(%d, F=%d) ", noAdjacente->vertice, noAdjacente->peso, fluxoMaximo);
            noAdjacente = noAdjacente->proximo;
        }
        fprintf(arquivoSaida, "\n");
    }

    fclose(arquivoSaida);
}

int fordFulkerson(Grafo *grafo, int origem, int sumidouro) {
    int u, v;
    Grafo *residual = criarGrafo(grafo->numVertices);

    // Copiar as arestas do grafo original para o grafo residual
    for (u = 0; u < grafo->numVertices; u++) {
        NoAdjacencia *noAdjacente = grafo->listaAdjacencia[u].cabeca;
        while (noAdjacente) {
            adicionarAresta(residual, u, noAdjacente->vertice, noAdjacente->peso);
            noAdjacente = noAdjacente->proximo;
        }
    }

    int fluxoMaximo = 0;

    while (1) {
        int visitado[grafo->numVertices];
        int pai[grafo->numVertices];
        int fila[grafo->numVertices];
        int frente = -1, tras = -1;
        memset(visitado, 0, sizeof(visitado));
        memset(pai, -1, sizeof(pai));

        fila[++tras] = origem;
        visitado[origem] = 1;

        // Realizar uma busca em largura no grafo residual
        while (frente < tras) {
            u = fila[++frente];
            NoAdjacencia *noAdjacente = residual->listaAdjacencia[u].cabeca;
            while (noAdjacente) {
                v = noAdjacente->vertice;
                if (!visitado[v] && noAdjacente->peso > 0) {
                    fila[++tras] = v;
                    pai[v] = u;
                    visitado[v] = 1;
                }
                noAdjacente = noAdjacente->proximo;
            }
        }

        // Se não houver mais caminhos de aumento, saia do loop
        if (!visitado[sumidouro])
            break;

        // Encontrar a capacidade mínima ao longo do caminho de aumento
        int fluxoCaminhoMinimo = INF;
        for (v = sumidouro; v != origem; v = pai[v]) {
            u = pai[v];
            NoAdjacencia *arestaUV = encontrarAresta(residual, u, v);
            fluxoCaminhoMinimo = min(fluxoCaminhoMinimo, arestaUV->peso);
        }

        // Atualizar os pesos das arestas no grafo residual
        for (v = sumidouro; v != origem; v = pai[v]) {
            u = pai[v];
            NoAdjacencia *arestaUV = encontrarAresta(residual, u, v);
            NoAdjacencia *arestaVU = encontrarAresta(residual, v, u);

            if (arestaUV)
                arestaUV->peso -= fluxoCaminhoMinimo;

            if (arestaVU)
                arestaVU->peso += fluxoCaminhoMinimo;
        }
        // Incrementar o fluxo máximo
        fluxoMaximo += fluxoCaminhoMinimo;
    }
    liberarGrafo(residual);
    return fluxoMaximo;
}

NoAdjacencia *encontrarAresta(Grafo *grafo, int u, int v) {
    if (!grafo || u < 0 || u >= grafo->numVertices) {
        return NULL;
    }

    NoAdjacencia *noAdjacente = grafo->listaAdjacencia[u].cabeca;
    while (noAdjacente) {
        if (noAdjacente->vertice == v) {
            return noAdjacente;
        }
        noAdjacente = noAdjacente->proximo;
    }
    return NULL;
}

void liberarGrafo(Grafo *grafo) {
    if (!grafo)
        return;

    for (int i = 0; i < grafo->numVertices; i++) {
        NoAdjacencia *atual = grafo->listaAdjacencia[i].cabeca;
        while (atual) {
            NoAdjacencia *proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
    }

    free(grafo->listaAdjacencia);
    free(grafo);
}

int main()
{
    Grafo *grafo = NULL;
    clock_t inicio = clock();
    FILE *arquivo = fopen("grafoFM-25-25-50.txt", "r");

    if (!arquivo)
    {
        perror("[Erro] arquivo inexistente\n");
        return 1;
    }

    if (!lerGrafo(&grafo, arquivo))
    {
        fclose(arquivo);
        liberarGrafo(grafo);
        perror("[Erro] ao ler grafo do arquivo\n");
        return 1;
    }
    fclose(arquivo);

    int origem = 0;
    int sumidouro = 1;
    int maximo = fordFulkerson(grafo, origem, sumidouro);
    clock_t fim = clock();
    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
    escreverArquivoSaida("output.txt", maximo, tempo, grafo);
    imprimirGrafo(grafo);
    liberarGrafo(grafo);

    return 0;
}