/**
 * @file arvore_m_filhos.c
 * @author Beatriz Braga Silva (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2023-06-01
 * 
 * @copyright Copyright (c) 2023
 * 
 */

//bibliotecas
#include "arvore_m_filhos.h"

//PROTOTIPAÇAO-------------------------------------------------------------

/**
 * @brief 
 * 
 * @param valor 
 * @return ArvM* 
 */
ArvM *alocaNohMFilhos(int valor) {
    ArvM *novoNoh = (ArvM*)malloc(sizeof(ArvM));
    if (novoNoh == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }
    novoNoh->cont = 0;
    for (int i = 0; i < T; i++) {
        novoNoh->valores[i] = valor;
        novoNoh->filhos[i] = NULL;
    }
    novoNoh->filhos[T] = NULL;
    return novoNoh;
}

/**
 * @brief 
 * 
 * @param arvM 
 * @param valor 
 */
void insereArvMFilhos(ArvM **arvM, int valor){

    int i;

    if ((*arvM) == NULL){
        (*arvM) == alocaNohMFilhos(valor);
    }else {
        if ((*arvM)->cont < T){
            i = (*arvM)->cont - 1;
            while( (valor < (*arvM)->valores[i]) && (i > 0 ) ){
                (*arvM)-> valores[i+1] = (*arvM)-> valores[i];
            }
            (*arvM)->valores [i] = valor;
            (*arvM)->cont ++;
       
        }else {
            i = 0;
            while( (i < (*arvM)->cont) && valor > ((*arvM)->valores[i]) )
                i++;
            insereArvMFilhos(&(*arvM) -> filhos[i],valor);
        }
    }
}

/**
 * @brief 
 * 
 * @param arv 
 */
//funcao percurso em ordem
void percursoOrdemMFilhos(ArvM *arv){
    
    int i;
    if (arv != NULL){
        for ( i = 0; i<arv->cont;i++){
            percursoOrdemMFilhos(arv ->filhos[i]);
            printf("[%d]", arv-> valores[i]);
        }
        percursoOrdemMFilhos(arv->filhos[i]);
    }

}

//feito
/**
 * @brief 
 * 
 * @param arv 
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




//--------------------------------------------------

ArvM *alocaNohMFilhos(int valor) {
    ArvM *novoNoh = (ArvM*)malloc(sizeof(ArvM));
    if (novoNoh == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }
    novoNoh->cont = 0;
    for (int i = 0; i < T; i++) {
        novoNoh->valores[i] = valor;
        novoNoh->filhos[i] = NULL;
    }
    novoNoh->filhos[T] = NULL;
    return novoNoh;
}

void insereArvMFilhos(ArvM **raiz, int valor) {
    if (*raiz == NULL) {
        *raiz = alocaNohMFilhos(valor);
        return;
    }
    if ((*raiz)->cont < T-1) { // Ainda há espaço neste nó
        int i = (*raiz)->cont - 1;
        while (i >= 0 && valor < (*raiz)->valores[i]) {
            (*raiz)->valores[i+1] = (*raiz)->valores[i];
            i--;
        }
        (*raiz)->valores[i+1] = valor;
        (*raiz)->cont++;
    } else { // Nó cheio, dividir
        int i = T-1;
        while (i >= 0 && valor < (*raiz)->valores[i])
            i--;
        ArvM *filho = (*raiz)->filhos[i+1];
        if (filho == NULL) {
            (*raiz)->filhos[i+1] = alocaNohMFilhos(valor);
        } else {
            insereArvMFilhos(&((*raiz)->filhos[i+1]), valor);
        }
    }
}

void percursoOrdemMFilhos(ArvM *raiz) {
    if (raiz != NULL) {
        for (int i = 0; i < raiz->cont; i++) {
            percursoOrdemMFilhos(raiz->filhos[i]);
            printf("%d ", raiz->valores[i]);
        }
        percursoOrdemMFilhos(raiz->filhos[raiz->cont]);
    }
}

void percursoPreOrdemMFilhos(ArvM *raiz) {
    if (raiz != NULL) {
        for (int i = 0; i < raiz->cont; i++) {
            printf("%d ", raiz->valores[i]);
            percursoPreOrdemMFilhos(raiz->filhos[i]);
        }
        percursoPreOrdemMFilhos(raiz->filhos[raiz->cont]);
    }
}

void percursoPosOrdemMFilhos(ArvM *raiz) {
    if (raiz != NULL) {
        for (int i = 0; i < raiz->cont; i++) {
            percursoPosOrdemMFilhos(raiz->filhos[i]);
            printf("%d ", raiz->valores[i]);
        }
        percursoPosOrdemMFilhos(raiz->filhos[raiz->cont]);
    }
}

int qtdValores(ArvM *raiz) {
    int total = raiz->cont;
    for (int i = 0; i <= raiz->cont; i++) {
        if (raiz->filhos[i] != NULL)
            total += qtdValores(raiz->filhos[i]);
    }
    return total;
}

int alturaArv(ArvM *raiz) {
    if (raiz == NULL)
        return 0;
    int maxAlturaFilho = 0;
    for (int i = 0; i <= raiz->cont; i++) {
        int alturaFilho = alturaArv(raiz->filhos[i]);
        if (alturaFilho > maxAlturaFilho)
            maxAlturaFilho = alturaFilho;
    }
    return 1 + maxAlturaFilho;
}

void imprimeNivel(ArvM *raiz) {
    int h = alturaArv(raiz);
    for (int i = 1; i <= h; i++) {
        imprimeNivelAux(raiz, i);
        printf("\n");
    }
}

void imprimeNivelAux(ArvM *raiz, int nivel) {
    if (raiz == NULL)
        return;
    if (nivel == 1) {
        for (int i = 0; i < raiz->cont; i++)
            printf("%d ", raiz->valores[i]);
    } else if (nivel > 1) {
        for (int i = 0; i <= raiz->cont; i++)
            imprimeNivelAux(raiz->filhos[i], nivel-1);
    }
}

int buscaValor(ArvM *raiz, int valor) {
    if (raiz == NULL)
        return 0;
    int i = 0;
    while (i < raiz->cont && valor > raiz->valores[i])
        i++;
    if (i < raiz->cont && valor == raiz->valores[i])
        return 1;
    if (raiz->filhos[i] != NULL)
        return buscaValor(raiz->filhos[i], valor);
    return 0;
}

int buscaMaiorValor(ArvM *raiz) {
    if (raiz == NULL)
        return -1; // Indicativo de que a árvore está vazia
    while (raiz->filhos[raiz->cont] != NULL)
        raiz = raiz->filhos[raiz->cont];
    return raiz->valores[raiz->cont - 1];
}

int buscaMenorValor(ArvM *raiz) {
    if (raiz == NULL)
        return -1; // Indicativo de que a árvore está vazia
    while (raiz->filhos[0] != NULL)
        raiz = raiz->filhos[0];
    return raiz->valores[0];
}

int removeArvM(ArvM **raiz, int valor) {
    // Implementação da remoção
}



//MAIN---------------------------------------------------------------------
int main(){

    //cria arv;
    ArvM *minhaArv;
    minhaArv = NULL;

    insereArvMFilhos(&minhaArv, 50);
    insereArvMFilhos(&minhaArv, 20);
    insereArvMFilhos(&minhaArv, 90);
    insereArvMFilhos(&minhaArv, 5);
    insereArvMFilhos(&minhaArv, 18);
    insereArvMFilhos(&minhaArv, 1);
    insereArvMFilhos(&minhaArv, 2);
    insereArvMFilhos(&minhaArv, 30);
    insereArvMFilhos(&minhaArv, 33);
    insereArvMFilhos(&minhaArv, 36);
    insereArvMFilhos(&minhaArv, 29);
    insereArvMFilhos(&minhaArv, 80);
    insereArvMFilhos(&minhaArv, 85);
    insereArvMFilhos(&minhaArv, 70);
    insereArvMFilhos(&minhaArv, 60);
    insereArvMFilhos(&minhaArv, 100);
    insereArvMFilhos(&minhaArv, 110);
    insereArvMFilhos(&minhaArv, 120);
    insereArvMFilhos(&minhaArv, 200);

    percursoOrdemMFilhos(minhaArv);
    percursoPreOrdemMFilhos(minhaArv);

}
