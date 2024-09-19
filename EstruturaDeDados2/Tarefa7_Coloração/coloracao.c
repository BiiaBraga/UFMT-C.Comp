//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    int arestas;
    VERTICE *adj; 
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
    g->arestas = 0;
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
int criaAresta(GRAFO* g, int v, int w, TIPOPESO p) {
    
    if (!g)
        return (false);
    if ((v < 0) || (v >= g->numVertices))
        return (false);
    if ((w < 0) || (w >= g->numVertices))
        return (false);

    ADJACENCIA* novo = criaAdjacencia(w, p);
    ADJACENCIA* reversa = criaAdjacencia(v, 0); 

    novo->prox = g->adj[v].cab;
    g->adj[v].cab = novo;

    reversa->prox = g->adj[w].cab;
    g->adj[w].cab = reversa;

    g->arestas++;

    return (true);
}

// Função para ler um arquivo de grafo e construir o grafo correspondente
GRAFO* lerArquivoDeGrafo(const char* nomeArquivo, int numVertices) {
    
    FILE* arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo");
        exit(1);
    }

    char linha[MAX_LINE_LENGTH];

    // Ignora as linhas de comentário (linhas que começam com "c")
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (linha[0] != 'c') {
            break;
        }
    }

    GRAFO* grafo = criaGrafo(numVertices);

    long int v, w;

    while (!feof(arquivo)) {
        fscanf (arquivo, "%*c %ld %ld\n", &v, &w);
        criaAresta(grafo, (v - 1), (w - 1), 0); 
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


int DSATUR(GRAFO *g) {
    int numVertices = g->numVertices;
    int numCromatico = 0;
    int *graus = (int *)malloc(numVertices * sizeof(int));
    int *saturacao = (int *)malloc(numVertices * sizeof(int));
    int *cor = (int *)malloc(numVertices * sizeof(int));
    int *ordenacao = (int *)malloc(numVertices * sizeof(int));

    // Inicializa os arrays de saturação, cores e graus
    for (int i = 0; i < numVertices; i++) {
        saturacao[i] = 0;
        cor[i] = -1;
        graus[i] = 0;
    }

    // Calcula os graus de cada vértice
    for (int v = 0; v < numVertices; v++) {
        ADJACENCIA *adj = g->adj[v].cab;
        while (adj != NULL) {
            graus[v]++;
            adj = adj->prox;
        }
        ordenacao[v] = v;
    }

    // Ordena os vértices em ordem decrescente de grau
    for (int i = 0; i < numVertices - 1; i++) {
        for (int j = i + 1; j < numVertices; j++) {
            if (graus[ordenacao[j]] > graus[ordenacao[i]]) {
                int temp = ordenacao[i];
                ordenacao[i] = ordenacao[j];
                ordenacao[j] = temp;
            }
        }
    }

    // Atribui cores aos vértices
    for (int i = 0; i < numVertices; i++) {
        int vertice = ordenacao[i];
        int corDisponivel = 1;
    
        // Vetor para verificar cores usadas pelos vizinhos
        int coresVizinhas[numVertices];
        for (int j = 0; j < numVertices; j++) {
            coresVizinhas[j] = 0;
        }
        
        // Marca as cores usadas pelos vizinhos
        ADJACENCIA *adj = g->adj[vertice].cab;
        while (adj != NULL) {
            int vizinho = adj->vertice;
            if (cor[vizinho] != -1) {
                coresVizinhas[cor[vizinho]] = 1;
            }
            adj = adj->prox;
        }

        // Encontra a primeira cor disponível
        while (true) {
            if (coresVizinhas[corDisponivel] == 0) {
                cor[vertice] = corDisponivel;
                break;
            }
            corDisponivel++;
        }

        numCromatico = (corDisponivel > numCromatico) ? corDisponivel : numCromatico;

        // Atualiza a saturação dos vértices vizinhos
        adj = g->adj[vertice].cab;
        while (adj != NULL) {
            int vizinho = adj->vertice;
            if (cor[vizinho] == -1) {
                saturacao[vizinho]++;
            }
            adj = adj->prox;
        }
    }

    free(graus);
    free(saturacao);
    free(cor);
    free(ordenacao);

    return numCromatico;
}


//main-----------------------------------------------------------------
int main() {

    const char *arquivoJean = "jean.col";
    const char *arquivoLe = "le450_25a.col";
    const char *arquivoMiles250 = "miles250.col";
    const char *arquivoMiles1000 = "miles1000.col";
    const char *arquivoR250 = "r250.1c.col";
    const char *arquivoR1000 = "r1000.1.col";

    // Leia os arquivos de entrada e constroi os grafos
    printf("criando grafos...\n\n");
    GRAFO *grafoJean = lerArquivoDeGrafo(arquivoJean, 80);
    GRAFO *grafoLe = lerArquivoDeGrafo(arquivoLe, 450);
    GRAFO *grafoMiles250 = lerArquivoDeGrafo(arquivoMiles250, 128);
    GRAFO *grafoMiles1000 = lerArquivoDeGrafo(arquivoMiles1000, 128);
    GRAFO *grafoR250 = lerArquivoDeGrafo(arquivoR250, 250);
    GRAFO *grafoR1000 = lerArquivoDeGrafo(arquivoR1000, 1000);

    //chama o algoritmo de dsatur q retorna o numero cromatico
    int numJean = DSATUR(grafoJean);
    int numLe = DSATUR(grafoLe);
    int numMiles250 = DSATUR(grafoMiles250);
    int numMiles1000 = DSATUR(grafoMiles1000);
    int numR250 = DSATUR(grafoR250);
    int numR1000 = DSATUR(grafoR1000);


    //impressão dos grafos e seus números cromáticos

    //-------------------- JEAN ------------------------//
    printf("\n\n-----GRAFO JEAN-----\n");
    printf("\n\nValor do número cromático: %d\n", numJean );
    //printf("A IMPRESSÃO DO GRAFO Jean EH: \n");
    //imprime(grafoJean);
    
    //-------------------- LE ------------------------//
    printf("\n\n-----GRAFO LE-----\n");
    printf("\n\nValor do número cromático: %d\n", numLe );
    //printf("A IMPRESSÃO DO GRAFO Le EH: \n");
    //imprime(grafoLe);

    //-------------------- MILES 250 ------------------------//
    printf("\n\n-----GRAFO MILES 250-----\n");
    printf("\n\nValor do número cromático: %d\n", numMiles250 );
    //printf("A IMPRESSÃO DO GRAFO MILES 250 EH: \n");
    //imprime(grafoMiles250);

    //-------------------- MILES 1000 ------------------------//
    printf("\n\n-----GRAFO MILES 1000-----\n");
    printf("\n\nValor do número cromático: %d\n", numMiles1000 );
    //printf("A IMPRESSÃO DO GRAFO MILES 1000 EH: \n");
    //imprime(grafoMiles1000);
    
    //-------------------- R 250 ------------------------//
    printf("\n\n-----GRAFO R 250-----\n");
    printf("\n\nValor do número cromático: %d\n", numR250 );
    //printf("A IMPRESSÃO DO GRAFO R 250 EH: \n");
    //imprime(grafoR250);

    //-------------------- R 1000 ------------------------//
    printf("\n\n-----GRAFO R 1000-----\n");
    printf("\n\nValor do número cromático: %d\n", numR1000 );
    //printf("A IMPRESSÃO DO GRAFO R 1000 EH: \n");
    //imprime(grafoR1000);

    //---------------------------------------------------//

    printf("-------------------------\n");

    return 0;
}
