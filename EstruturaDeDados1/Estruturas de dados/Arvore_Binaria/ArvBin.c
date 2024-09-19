/**
 * @file ArvBin.c
 * @author Beatriz Braga (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2023-05-26
 * 
 * @copyright Copyright (c) 2023
 * 
 */

//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//struct
struct tipo_noh{
    int dado;
    struct tipo_dado *esq;
    struct tipo_dado *dir;
};
typedef struct tipo_noh Noh;

//prototipação
void insereArvBin(Noh**, int);
void percursoOrdem(Noh*);
void percursoOrdemDecrescente(Noh*);
void percursoPreOrdem(Noh*);
void percursoPosOrdem(Noh*);
int alturaArvBin(Noh*);
void imprimeNosPorNivel(Noh*, int);
int contNohTotal(Noh*);
int buscaMaiorValor(Noh*);
int buscaMenorValor(Noh*);
void removeArvBin(Noh**, int);
int qtd_valores_maiores_que(Noh *arv, int valor);
int calculaSomaArvore(Noh* arv);

//IMPLEMENTAÇÃO-----------------------------------------------------------------------

/**
 * @brief Funçao que insere na arvore binaria
 * 
 * @param arv arvore binaria
 * @param valor valor a ser inserido
 */
void insereArvBin(Noh **arv, int valor){

    Noh *novo_noh;
    
    //verifica se vai criar a raiz ou nao
    if(*arv==NULL){
        
        novo_noh = (Noh *) malloc(sizeof(Noh));
        novo_noh->dado = valor;
        novo_noh->esq = NULL;
        novo_noh->dir = NULL;
        (*arv) = novo_noh;

    } else {

        if(valor < (*arv)->dado){
            insereArvBin(&(*arv)->esq, valor);
        } else {
            insereArvBin(&(*arv)->dir, valor);
        }
    }
}

/**
 * @brief Funcao que percorre a arvore em ORDEM.
 * 
 * @param arv Referencia da arvore.
 */
void percursoOrdem(Noh *arv){

    if(arv != NULL){
        percursoOrdem(arv->esq);
        printf("%d ", arv->dado);
        percursoOrdem(arv->dir); 
    }
}

/**
 * @brief Função que imprime a arvore decrescente
 * 
 * @param arv referencia da arvore
 */
void percursoOrdemDecrescente(Noh *arv){

    if(arv != NULL){
        percursoOrdemDecrescente(arv->dir);
        printf("%d ", arv->dado);
        percursoOrdemDecrescente(arv->esq); 
    }
}

/**
 * @brief Funcao que percorre a árvore em PRE-ORDEM.
 * 
 * @param arv Referencia da arvore.
 */
void percursoPreOrdem(Noh *arv){

    if(arv != NULL){
        printf("%d ", arv->dado);
        percursoPreOrdem(arv->esq);
        percursoPreOrdem(arv->dir);
    }
}

/**
 * @brief Funcao quer percorre a arvore em POS-ORDEM.
 * 
 * @param arv Referencia para arvore.
 */
void percursoPosOrdem(Noh *arv){

    if(arv != NULL){
        percursoPosOrdem(arv->esq);
        percursoPosOrdem(arv->dir);
        printf("%d ", arv->dado);
    }
}

/**
 * @brief Funcao que calcula a altura da arvore.
 * 
 * 
 * @param arv Referencia da arvore.
 * @return int Valor da altura.
 */
int alturaArvBin(Noh *arv){
    
    if(arv == NULL){
        return -1;

    } else {

        int n_esq = alturaArvBin(arv->esq);
        int n_dir = alturaArvBin(arv->dir);

        if (n_esq > n_dir){
            return n_esq + 1;
        } else {
            return n_dir + 1;
        }
    }
}

/**
 * @brief Imprime os valores de um determinado nivel.
 * 
 * @param arv Referencia da arvore.
 * @param nivel Nivel a ser impresso.
 */
void imprimeNosPorNivel(Noh *arv, int nivel){

    if (arv != NULL) {
        if (nivel == 0) {
            printf("%d ", arv->dado);
        } else {
            imprimeNosPorNivel(arv->esq, nivel-1); 
            imprimeNosPorNivel(arv->dir, nivel-1);
        }
    }
}

/**
 * @brief funçao que contabiliza a quantidade de valores na arvore.
 * 
 * @param arv Referencia da arvore.
 * @return int contabilidade.
 */
int contNohTotal(Noh *arv){

    if (arv == NULL){
        return 0;

    } else {

        int n_esq = contNohTotal(arv->esq);
        int n_dir = contNohTotal(arv->dir);

        return n_esq + n_dir + 1;
    }
}

/**
 * @brief Funcao que busca o maior valor da arvore.
 * 
 * @param arv Referencia da arvore.
 * @return int maior valor.
 */
int buscaMaiorValor(Noh *arv){

    if(arv->dir == NULL){

        return arv->dado;

    } else {

        return buscaMaiorValor(arv->dir); 
    }

    return -1;
}

/**
 * @brief Funcao que busca o menor valor da arvore.
 * 
 * @param arv Referencia da arvore.
 * @return int menor valor.
 */
int buscaMenorValor(Noh *arv){

    if(arv->esq == NULL){
        
        return arv->dado;

    } else {

        return buscaMenorValor(arv->esq); 
    }

    return -1;

}   

/**
 * @brief função que remove valor da arvore binaria
 * 
 * @param arv referencia da arvore
 * @param valor valor a ser removido
 */
void removeArvBin(Noh **arv, int valor) {
    
    int number;

    if ((*arv) != NULL) {
        if ((*arv)->dado == valor) {
            if (((*arv)->esq == NULL) && ((*arv)->dir == NULL)) {
                free((*arv));
                (*arv) = NULL;
            } else if ((*arv)->esq != NULL) {
                number = buscaMaiorValor((*arv)->esq);
                (*arv)->dado = number;
                removeArvBin(&(*arv)->esq, number);
            } else if ((*arv)->dir != NULL) {
                number = buscaMenorValor((*arv)->dir);
                (*arv)->dado = number;
                removeArvBin(&(*arv)->dir, number);
            }
        } else if (valor < (*arv)->dado) {
            removeArvBin(&(*arv)->esq, valor);
        } else { // Correção: alterado para 'else' em vez de 'else if'
            removeArvBin(&(*arv)->dir, valor);
        }
    }
}

/**
 * @brief Função que calcula e retorna a quantidade de noh maiores queo valor dado tem na arvore
 * 
 * @param arv referencia da arvore
 * @param valor valor para calcular quantos nós tem dados maiores
 * @return int qtd de numeros maiores que o valor dado no parametro
 */
int qtd_valores_maiores_que(Noh *arv, int valor){

    if (arv == NULL){
        return 0;
    } 

    int cont = 0;

    if (arv->dado > valor){
        cont++;
    }

    cont += qtd_valores_maiores_que(arv->esq, valor);
    cont += qtd_valores_maiores_que(arv->dir, valor);

    return cont;

}

/**
 * @brief função que calcula o somatório de todos os valores da arvore
 * 
 * @param arv referencia da arvore
 * @return int soma de todos os nohs da arvore
 */
int calculaSomaArvore(Noh* arv) {
    if (arv == NULL) {
        return 0;
    } else {
        int somaEsquerda = calculaSomaArvore(arv->esq);
        int somaDireita = calculaSomaArvore(arv->dir);
        return arv->dado + somaEsquerda + somaDireita;
    }
}

//MAIN---------------------------------------------------------------------------------

int main(){

    Noh *minha_arv_bin;
    minha_arv_bin = NULL;

    printf("Inserindo valores na arvore...\n\n");
    insereArvBin(&minha_arv_bin, 5);
    insereArvBin(&minha_arv_bin, 2);
    insereArvBin(&minha_arv_bin, 8);
    insereArvBin(&minha_arv_bin, 1);
    insereArvBin(&minha_arv_bin, 4);
    insereArvBin(&minha_arv_bin, 7);
    insereArvBin(&minha_arv_bin, 9);

    printf("Impressão em ordem:\n");
    percursoOrdem(minha_arv_bin);
    printf("\n\n");

    printf("Impressão em ordem descrescente:\n");
    percursoOrdemDecrescente(minha_arv_bin);
    printf("\n\n");

    printf("Impressão em preh ordem:\n");
    percursoPreOrdem(minha_arv_bin);
    printf("\n\n");

    printf("Impressão em pos ordem:\n");
    percursoPosOrdem(minha_arv_bin);
    printf("\n\n");

    printf("Removendo valores da arvore...\n");
    removeArvBin(&minha_arv_bin, 2);
    removeArvBin(&minha_arv_bin, 8);
    removeArvBin(&minha_arv_bin, 4);

    printf("Impressão em ordem depois da remoção:\n");
    percursoOrdem(minha_arv_bin);
    printf("\n\n");

    printf("A altura dessa arvore eh %d\n", alturaArvBin(minha_arv_bin));

    printf("A quantidade de nohs eh de : %d\n", contNohTotal(minha_arv_bin));

    printf("Escolha um valor para verificar quantos nohs maiores que ele ha na arvore:\n");
    int number;
    scanf("%d", &number);
    printf("A quantidade de nohs maiores que %d é %d\n", number,qtd_valores_maiores_que(minha_arv_bin, number));

    printf("A soma de todos os valores da arvore eh: %d\n", calculaSomaArvore(minha_arv_bin));

    
}