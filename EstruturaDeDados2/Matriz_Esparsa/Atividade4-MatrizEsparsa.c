#include <stdio.h>
#include <stdlib.h>

typedef struct tempNo {
    float valor;
    int coluna;
    struct tempNo* prox;
}NO;
typedef NO* PONT;

typedef struct {
    PONT* A;
    int linhas;
    int colunas;
} MATRIZ;

MATRIZ *inicializarMatriz(int lin, int col){
    int i;
    
    MATRIZ *novo;
    
    novo = (MATRIZ *) malloc (sizeof(MATRIZ));
    
    novo->A = (PONT *) malloc(lin*sizeof(PONT));
    novo->linhas = lin;
    novo->colunas = col;
    for(i=0;i<lin;i++)
        novo->A[i] = NULL;
    
    return novo;
}

void imprimeMatriz(MATRIZ* m){
    for(int l=0; l < m->linhas; l++){
        if(m->A[l] != NULL){
            PONT c = m->A[l];
            while( c != NULL){
                printf("  [%f|(%d,%d)]",c->valor,l,c->coluna);
                c = c->prox;
            }
            printf("\n");
        }
    }
}

// função que insere um valor na matriz
int insereMatriz(MATRIZ* m, int lin, int col, float val){
   // Verifique se a posição (lin, col) está dentro dos limites da matriz
    if (lin < 0 || lin >= m->linhas || col < 0 || col >= m->colunas) {
        printf("[ERROR] Posição fora dos limites da matriz.\n");
        return 0; // Retorna 0 para indicar erro
    }
    
    // Crie um novo nó com o valor especificado
    PONT novo = (PONT)malloc(sizeof(NO));
    novo->valor = val;
    novo->coluna = col;
    novo->prox = NULL;

    // Percorra a lista da linha correspondente
    PONT anterior = NULL;
    PONT atual = m->A[lin];

    while (atual != NULL && atual->coluna < col) {
        anterior = atual;
        atual = atual->prox;
    }

    // Se o nó já existe na posição (lin, col), atualize o valor
    if (atual != NULL && atual->coluna == col) {
        atual->valor = val;
        free(novo); // Libere o nó criado, pois não é necessário
    } else {
        // Insira o novo nó na lista ligada da linha correspondente
        if (anterior == NULL) {
            // Inserir no início da lista
            novo->prox = m->A[lin];
            m->A[lin] = novo;
        } else {
            // Inserir após o nó anterior
            novo->prox = anterior->prox;
            anterior->prox = novo;
        }
    }

    return 1; // Retorna 1 para indicar sucesso
}

// função que retorna o valor
float ValorMatriz(MATRIZ* m, int lin, int col){
   // Verifique se a posição (lin, col) está dentro dos limites da matriz
    if (lin < 0 || lin >= m->linhas || col < 0 || col >= m->colunas) {
        printf("[ERROR] A posição fora dos limites da matriz!\n");
        return 0.0; // Retorna 0.0 para indicar erro
    }

    // Percorra a lista da linha correspondente procurando pelo valor
    PONT atual = m->A[lin];

    while (atual != NULL && atual->coluna < col) {
        atual = atual->prox;
    }

    // Se o nó existe na posição (lin, col), retorne o valor
    if (atual != NULL && atual->coluna == col) {
        return atual->valor;
    } else {
        // Valor não encontrado, retorne 0.0
        return 0.0;
    }
}

int excluirMatriz(MATRIZ *m, int lin, int col){
    // Verifique se a posição (lin, col) está dentro dos limites da matriz
    if (lin < 0 || lin >= m->linhas || col < 0 || col >= m->colunas) {
        printf("[ERROR]A posição fora dos limites da matriz!\n");
        return 0; // Retorna 0 para indicar erro
    }

    // Percorra a lista da linha correspondente procurando pelo valor
    PONT anterior = NULL;
    PONT atual = m->A[lin];

    while (atual != NULL && atual->coluna < col) {
        anterior = atual;
        atual = atual->prox;
    }

    // Se o nó existe na posição (lin, col), remova-o
    if (atual != NULL && atual->coluna == col) {
        if (anterior == NULL) {
            // Remover o primeiro nó da lista
            m->A[lin] = atual->prox;
        } else {
            // Remover um nó intermediário ou o último nó da lista
            anterior->prox = atual->prox;
        }
        free(atual); // Liberar o nó removido
        return 1; // Retorna 1 para indicar sucesso
    } else {
        // Valor não encontrado, não há nada para excluir
        return 0; // Retorna 0 para indicar erro
    }
}

MATRIZ* multEscalarMatriz(MATRIZ* m, int number) {
    MATRIZ* result = inicializarMatriz(m->linhas, m->colunas); // Inicializa a matriz resultado

    // Percorre a matriz original
    for (int l = 0; l < m->linhas; l++) {
        if (m->A[l] != NULL) {
            PONT c = m->A[l];
            while (c != NULL) {
                // Multiplica o valor pelo escalar x e insere na matriz resultado
                float novo_valor = c->valor * number;
                insereMatriz(result, l, c->coluna, novo_valor);
                c = c->prox;
            }
        }
    }

    return result;
}

float somatorioMatriz(MATRIZ* m) {
    float somatorio = 0.0;

    for (int lin = 0; lin < m->linhas; lin++) {
        if (m->A[lin] != NULL) {
            PONT c = m->A[lin];
            while (c != NULL) {
                somatorio += c->valor;
                c = c->prox;
            }
        }
    }

    return somatorio;
}

MATRIZ* soma2Matriz(MATRIZ* m, MATRIZ* n) {
    if (m->linhas != n->linhas || m->colunas != n->colunas) {
        printf("[ERROR] As matrizes devem ter o mesmo número de linhas e colunas.\n");
        return NULL;
    }

    MATRIZ* result = inicializarMatriz(m->linhas, m->colunas);

    for (int lin = 0; lin < m->linhas; lin++) {
        if (m->A[lin] != NULL || n->A[lin] != NULL) {
            PONT c1 = m->A[lin];
            PONT c2 = n->A[lin];

            while (c1 != NULL || c2 != NULL) {
                int coluna_atual = (c1 != NULL) ? c1->coluna : (c2 != NULL) ? c2->coluna : -1;

                if (c1 != NULL && coluna_atual == c1->coluna) {
                    if (c2 != NULL && coluna_atual == c2->coluna) {
                        // Se a coluna existe em ambas as matrizes, some os valores
                        float novo_valor = c1->valor + c2->valor;
                        insereMatriz(result, lin, coluna_atual, novo_valor);
                        c1 = c1->prox;
                        c2 = c2->prox;
                    } else {
                        // Se a coluna existe apenas em m, copie o valor de m
                        insereMatriz(result, lin, coluna_atual, c1->valor);
                        c1 = c1->prox;
                    }
                } else if (c2 != NULL && coluna_atual == c2->coluna) {
                    // Se a coluna existe apenas em n, copie o valor de n
                    insereMatriz(result, lin, coluna_atual, c2->valor);
                    c2 = c2->prox;
                }
            }
        }
    }

    return result;
}

// A função main não deve ser alterada quando for enviar
int main(){
    
    MATRIZ *m, *n, *sum;
    int col,lin,qtvalores;
    int colVal,linVal;
    float val;
    
    // ler dados para a primeira matriz
    scanf("%d",&qtvalores);
    scanf("%d",&lin);
    scanf("%d",&col);

    m = inicializarMatriz(lin,col);
    
    for(int i=0; i<qtvalores; i++){
        scanf("%d",&linVal);
        scanf("%d",&colVal);
        scanf("%f",&val);
        insereMatriz(m,linVal,colVal,val);
    }
    
    // ler dados para a segunda matriz
    scanf("%d",&qtvalores);
    scanf("%d",&lin);
    scanf("%d",&col);

    n = inicializarMatriz(lin,col);
    
    for(int i=0; i<qtvalores; i++){
        scanf("%d",&linVal);
        scanf("%d",&colVal);
        scanf("%f",&val);
        insereMatriz(n,linVal,colVal,val);
    }
    
    // realiza a soma das duas matrizes
    sum = soma2Matriz(m,n);
    
    // imprime a matriz resultante
    imprimeMatriz(sum);

    return 0;
}