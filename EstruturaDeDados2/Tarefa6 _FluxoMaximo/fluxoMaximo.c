//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

//constante
#define MAX_LINE_LENGTH 1024
#define true 1
#define false 0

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

//struct grafo
typedef struct grafo {
    int numVertices;
    int numArestas;
    VERTICE *adj;
    int fonte;
    int sumidouro;
} GRAFO;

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
    g->numArestas = 0;
    g->adj = (VERTICE *) malloc (numVertices*sizeof(VERTICE));

    for(int i =0; i < numVertices; i++)
        g->adj[i].cab = NULL;

    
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
int criaAresta(GRAFO* grafo, int v, int w, TIPOPESO peso) {

    if (grafo == NULL)
        return (false);
    if ((v < 0) || (v >= grafo->numVertices))
        return (false);
    if ((w < 0) || (w >= grafo->numVertices))
        return (false);

    ADJACENCIA *novoNo = criaAdjacencia(w, peso);
    ADJACENCIA *anterior = NULL;
    ADJACENCIA *atual = grafo->adj[v].cab;

    while (atual && atual->vertice < w) {
        anterior = atual;
        atual = atual->prox;
    }

    if (anterior)
        anterior->prox = novoNo;
    grafo->adj[v].cab = novoNo;

    novoNo->prox = atual;
    grafo->numArestas++;

    return true;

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
    int numArestas = 0;

    // Determine o número de vértices e arestas no arquivo
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (linha[0] == 'p') {
            if (sscanf(linha, "p max %d %d", &numVertices, &numArestas) == 2) {
                break;
            }
        }
    }

    GRAFO* grafo = criaGrafo(numVertices);

    int v, w;
    TIPOPESO p;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (linha[0] == 'a') {
            if (sscanf(linha, "a %d %d %d", &v, &w, &p) == 3) {
                if (!criaAresta(grafo, v - 1, w - 1, p)) {
                }
            }
        }
    }

    fclose(arquivo);

    printf("\nO Grafo do arquivo %s foi iniciado!", nomeArquivo);
    return grafo;
}

void imprime(GRAFO* g) {
    printf("Vertices: %d, Arestas: %d \n", g->numVertices, g->numArestas);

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

ADJACENCIA *encontrarAresta(GRAFO *grafo, int u, int v) {
    if (grafo == NULL || u < 0 || u >= grafo->numVertices) {
        return NULL;
    }

    ADJACENCIA *noAdjacente = grafo->adj[u].cab;
    while (noAdjacente) {
        if (noAdjacente->vertice == v) {
            return noAdjacente;
        }
        noAdjacente = noAdjacente->prox;
    }
    return NULL;
}

int menor(int a, int b) {
    int menor = a;
    if (b < a) {
        menor = b;
    }
    return menor;
}

void freeGrafo(GRAFO *grafo) {
    
    if (grafo == NULL){
        return;
    }

    int i;

    for (i = 0; i < grafo->numVertices; i++) {

        ADJACENCIA *atual = grafo->adj[i].cab;

        while (atual) {
            ADJACENCIA *prox = atual->prox;
            free(atual);
            atual = prox;
        }

    }

    free(grafo->adj);
    free(grafo);
}

int fluxoMaximo(GRAFO *grafo, int origem, int sumidouro) {
    int fluxoMaximo = 0;

    while (1) {
        int visitado[grafo->numVertices];
        int pai[grafo->numVertices];
        int fila[grafo->numVertices];
        int frente = -1, tras = -1;
        
        // Inicialize visitado e pai
        memset(visitado, 0, sizeof(visitado));
        memset(pai, -1, sizeof(pai));

        fila[++tras] = origem;
        visitado[origem] = 1;

        while (frente < tras) {
            int u = fila[++frente];
            ADJACENCIA *noAdjacente = grafo->adj[u].cab;

            while (noAdjacente) {
                int v = noAdjacente->vertice;
                if (!visitado[v] && noAdjacente->peso > 0) {
                    fila[++tras] = v;
                    pai[v] = u;
                    visitado[v] = 1;
                }
                noAdjacente = noAdjacente->prox;
            }
        }

        // Se não houver mais caminhos de aumento, saia do loop
        if (!visitado[sumidouro])
            break;

        int fluxoCaminhoMinimo = INT_MAX;

        for (int v = sumidouro; v != origem; v = pai[v]) {
            int u = pai[v];
            ADJACENCIA *arestaUV = encontrarAresta(grafo, u, v);

            if (arestaUV)
                fluxoCaminhoMinimo = menor(fluxoCaminhoMinimo, arestaUV->peso);
        }

        // Atualizar os pesos das arestas no grafo residual
        for (int v = sumidouro; v != origem; v = pai[v]) {
            int u = pai[v];
            ADJACENCIA *arestaUV = encontrarAresta(grafo, u, v);
            ADJACENCIA *arestaVU = encontrarAresta(grafo, v, u);

            if (arestaUV)
                arestaUV->peso -= fluxoCaminhoMinimo;

            if (arestaVU)
                arestaVU->peso += fluxoCaminhoMinimo;
        }

        // Incrementar o fluxo máximo
        fluxoMaximo += fluxoCaminhoMinimo;
    }

    return fluxoMaximo;
}

//main-----------------------------------------------------------------
int main() {

    //const char *arquivo25 = "teste.txt";
    const char *arquivo25 = "grafoFM-25-25-50.txt";
    const char *arquivo50 = "grafoFM-50-50-100.txt";
    const char *arquivo100 = "grafoFM-100-100-500.txt";

    //FILE *arquivoSaida25 = fopen("saidaTeste.txt", "w");
    FILE *arquivoSaida25 = fopen("saidaGrafoFM-25-25-50.txt", "w"); 
    FILE *arquivoSaida50 = fopen("saidaGrafoFM-50-50-100.txt", "w"); 
    FILE *arquivoSaida100 = fopen("saidaGrafoFM-100-100-500.txt", "w"); 

    if (arquivoSaida25 == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }

    if (arquivoSaida50 == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }
    
    if (arquivoSaida100 == NULL) {
        perror("Erro ao abrir o arquivo de saída");
        exit(1);
    }

    // Leia os arquivos de entrada e constroi os grafos
    GRAFO *grafo25 = lerArquivoDeGrafo(arquivo25);
    GRAFO *grafo50 = lerArquivoDeGrafo(arquivo50);
    GRAFO *grafo100 = lerArquivoDeGrafo(arquivo100);

    int origem = 0;
    int sumidouro = 1;

    //-------------------- 25 ------------------------//
    
    printf("\n\n-----GRAFO 25-----\n");
    fprintf(arquivoSaida25, "------------ 25 -----------\n");
    //imprime o grafo
    //printf("A IMPRESSÃO DO GRAFO 25 EH: \n");
    //imprime(grafo25);

    int fluxo25 = fluxoMaximo(grafo25, origem, sumidouro);

    fprintf(arquivoSaida25, "\nValor do fluxo máximo: %d\n\n", fluxo25);
    printf("Valor do fluxo máximo: %d\n\n", fluxo25);

    fprintf(arquivoSaida25, "Configuração do Grafo com Uso das Folgas:\n\n");

    for (int i = 0; i < grafo25->numVertices; i++) {
        fprintf(arquivoSaida25, "v%d: ", i);
        ADJACENCIA *noAdjacente25 = grafo25->adj[i].cab;
        while (noAdjacente25) {
            // Use o valor de fluxoMaximo como valor de folga
            fprintf(arquivoSaida25, "v%d(%d, F=%d) ", noAdjacente25->vertice, noAdjacente25->peso, fluxo25);
            noAdjacente25 = noAdjacente25->prox;
        }
        fprintf(arquivoSaida25, "\n");
    }

    //-------------------- 50 ------------------------//
    
    printf("\n-----GRAFO 50-----\n");
    fprintf(arquivoSaida50, "------------ 50 -----------\n");
    //imprime o grafo
    //printf("A IMPRESSÃO DO GRAFO 50 EH: \n");
    //imprime(grafo50);

    int fluxo50 = fluxoMaximo(grafo50, origem, sumidouro);

    fprintf(arquivoSaida50, "\nValor do fluxo máximo: %d\n\n", fluxo50);
    printf("Valor do fluxo máximo: %d\n\n", fluxo50);

    fprintf(arquivoSaida50, "Configuração do grafo com uso das folgas: \n\n");

    for (int i = 0; i < grafo50->numVertices; i++) {
        fprintf(arquivoSaida50, "v%d: ", i);
        ADJACENCIA *noAdjacente50 = grafo50->adj[i].cab;
        while (noAdjacente50) {
            // Use o valor de fluxoMaximo como valor de folga
            fprintf(arquivoSaida50, "v%d(%d, F=%d) ", noAdjacente50->vertice, noAdjacente50->peso, fluxo50);
            noAdjacente50 = noAdjacente50->prox;
        }
        fprintf(arquivoSaida50, "\n");
    }

    //-------------------- 100 ------------------------//

    printf("\n-----GRAFO 100-----\n");
    fprintf(arquivoSaida100, "------------ 100 -----------\n");
    //imprime o grafo teste
    //printf("A IMPRESSÃO DO GRAFO 100 EH: \n\n");
    //imprime(grafo100);

    int fluxo100 = fluxoMaximo(grafo100, origem, sumidouro);

    fprintf(arquivoSaida100, "\nValor do fluxo máximo: %d\n", fluxo100);
    printf("Valor do fluxo máximo: %d\n\n", fluxo100);

    fprintf(arquivoSaida100, "Configuração do grafo com uso das folgas: \n\n");

    for (int i = 0; i < grafo100->numVertices; i++) {
        fprintf(arquivoSaida100, "v%d: ", i);
        ADJACENCIA *noAdjacente100 = grafo100->adj[i].cab;
        while (noAdjacente100) {
            // Use o valor de fluxoMaximo como valor de folga
            fprintf(arquivoSaida100, "v%d(%d, F=%d) ", noAdjacente100->vertice, noAdjacente100->peso, fluxo100);
            noAdjacente100 = noAdjacente100->prox;
        }
        fprintf(arquivoSaida100, "\n");
    }
    

    //---------------------------------------------------//
    // Fechar os arquivos de saída
    fclose(arquivoSaida25);
    fclose(arquivoSaida50);
    fclose(arquivoSaida100);

    return 0;
}
