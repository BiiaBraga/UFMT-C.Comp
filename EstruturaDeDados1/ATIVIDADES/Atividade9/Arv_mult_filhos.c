/**
 * @file Arv_mult_filhos.c
 * @author Beatriz Braga Silva
 * @author Lucas Silva Cardoso dos Santos
 * @brief 
 * @version 0.1
 * @date 2023-06-02
 * 
 * @copyright Copyright (c) 2023
 * 
 */

//bibliotecas
#include "arvMFilhos.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief função que aloca novo noh na arvore
 * 
 * @param valor valor a ser alocado no noh
 * @return ArvM* referencia para a arvore
 */
ArvM *alocaNohMFilhos(int valor){

    int i;
    ArvM *novo_noh;

    novo_noh = (ArvM *) malloc (sizeof(ArvM));
    for (i = 0; i < T; i++){
        novo_noh->valores[i] = 0;
        novo_noh->filhos[i] = NULL;
    }

    novo_noh->filhos[i] = NULL; 
    novo_noh->valores[0] = valor;
    novo_noh->cont = 1;

    return novo_noh;
}

/**
 * @brief função que insere valor na arvore
 * 
 * @param arvM referencia para arvore
 * @param valor valor a ser inserido na arvore
 */
void insereArvM(ArvM **arv, int valor){
    
    int i;
    
    if ((*arv) == NULL){
        (*arv) = alocaNohMFilhos(valor); 

    } else {

        if ((*arv)->cont < T){ 

            i = (*arv)->cont-1;

            while((valor < (*arv)->valores[i]) && (i >= 0)){
                (*arv)->valores[i+1] = (*arv)->valores[i];
                i--;
            }

            (*arv)->valores[i+1] = valor;
            (*arv)->cont++;

        } else {

            i = 0;
            while ((i < T) && ((*arv)->valores[i] < valor)) 
                i++;

            insereArvM(&(*arv)->filhos[i], valor);
        }
    }
}

/**
 * @brief funçaõ que imprime a arvore em pré ordem
 * 
 * @param arv referencia da arvore
 */
void percursoPreOrdemMFilhos(ArvM *arv){

    int i;
    
    if (arv != NULL){

        for (i=0; i<arv->cont; i++)
            printf("[%d]",arv->valores[i]);
            
        for(i=0; i<= arv->cont; i++)
            percursoPreOrdemMFilhos(arv->filhos[i]);
    }
}

/**
 * @brief funçaõ que calcula a altura da arvore
 * 
 * @param arv referencia para a altura
 * @return int o valor referente a altura
 */
int alturaArvM(ArvM *arv) {
    
    if (arv == NULL) {
        return 0;
    }

    int max_altura = 0;

    for (int i = 0; i < 4; i++) {
        int altura_filho = alturaArvM(arv->filhos[i]);
        if (altura_filho > max_altura) {
            max_altura = altura_filho;
        }
    }

    return max_altura + 1;
}

/**
 * @brief função que le o arquivo e cria a matriz
 * 
 * @param nomeArq referencia para o nome do file
 * @param Line 
 * @param Col
 * @return int** 
 */
int **read_file(const char *nomeArq, int *Line, int *Col) {
    
    //abre o arquivo
    FILE *file = fopen(nomeArq, "r");

    //verifica se o arquivo estah vazio
    if (file == NULL) {
        printf("[ERRO]\n");
        return NULL;
    }

    int linha, coluna;

    //le o dados do arquivo
    fscanf(file, "%d", &linha);
    fscanf(file, "%d", &coluna);

    //aloca a matriz
    int **matriz = malloc(linha * sizeof(int *));

    for (int i = 0; i < linha; i++) {
        matriz[i] = malloc(coluna * sizeof(int));
        for (int j = 0; j < coluna; j++) {
            fscanf(file, "%d", &matriz[i][j]);
        }
    }

    fclose(file);

    *Line = linha;
    *Col = coluna;
    return matriz;
}


void insere_arv_line_col(int **matriz, ArvM **arvLine, ArvM **arvCol, int line, int col) {
    
    int i, j;

    for (i = 0; i < line; i++) {
        for (j = 0; j < col; j++) {
            insereArvM(arvLine, matriz[i][j]);
        }
    }

    for (i = 0; i < col; i++) {
        for (int j = 0; j < line; j++) {
            insereArvM(arvCol, matriz[j][i]);
        }
    }
}

/**
 * @brief função que imprime a matriz
 * 
 * @param mat referencia para a matriz
 * @param linha referencia para qtd de linhas
 * @param coluna  referencia para qtd de colunas
 */
void print_matriz(int **matriz, int linha, int coluna) {
    
    printf("Matriz:\n");

    for (int i = 0; i < linha; i++) {
        printf("[");
        for (int j = 0; j < coluna; j++) {
            printf("%d ", matriz[i][j]);
        }
        printf("]\n");
    }
    printf("\n");
}

//MAIN---------------------------------------------------------------------------------------------------
int main() {

    printf("\n\n");
    printf("          P  /_\\  P                                  \n");
    printf("         /_\\_|_|_/_\\                                \n");
    printf("     n_n | ||. .|| | n_n           Bem vindo ao       \n");
    printf("     |_|_|nnnn nnnn|_|_|         Trabalho 9 sobre     \n");
    printf("    |" "  |  |_|  |"  " |             arvore de multiplos    \n");
    printf("    |_____| ' _ ' |_____|             filhos!         \n");
    printf("          \\__|_|__/                                  \n");
    printf("\n\n");

    int **matriz;
    int linha, coluna;

    ArvM *arvLine = NULL;
    ArvM *arvCol = NULL;

    //aloca a matriz
    matriz = read_file("dadosMatriz.txt", &linha, &coluna);

    //imprime a matriz
    print_matriz(matriz, linha, coluna);

    insere_arv_line_col(matriz, &arvLine, &arvCol, linha, coluna);

    //imprime em  pre ordem (linha) 
    printf("Impressão em pré ordem (linha): \n");
    printf("[");
    percursoPreOrdemMFilhos(arvLine);
    printf("]\n");
    printf("Altura: %d\n\n", alturaArvM(arvLine));

    //imrpime em pre ordem (coluna)
    printf("Impressão em pre-ordem (coluna): \n");
    printf("[");
    percursoPreOrdemMFilhos(arvCol);
    printf("]\n");
    printf("Altura: %d\n\n", alturaArvM(arvCol));

    printf("         ☆┌─┐   ─┐☆                                   \n");
    printf("          │▒│ /▒/                                     \n");
    printf("          │▒│/▒/                                      \n");
    printf("          │▒ /▒/─┬─┐                FIM.               \n");
    printf("          │▒│▒|▒│▒│         Ate semestre que vem!     \n");
    printf("          ┌┴─┴─┐-┘─┘          Boas mini ferias!!       \n");
    printf("          │▒┌──┘▒▒▒│          ass: Lucas e Bia         \n");
    printf("          └┐▒▒▒▒▒▒┌┘                                   \n");
    printf("          └┐▒▒▒▒┌┘                                    \n");
    printf("\n\n");

}