#include <stdio.h>
#include <stdlib.h>

typedef struct sNoA {
    int chave;
    struct sNoA *esq;
    struct sNoA *dir;
} TNoA;

TNoA *cria(void) {
    return NULL;
}

void printTree(TNoA* root, int level) {
    if (root == NULL)
        return;

    printTree(root->dir, level + 1);
    
    for (int i = 0; i < level; i++)
        printf("    ");
    
    printf("%d\n", root->chave);
    
    printTree(root->esq, level + 1);
}

void imprime(TNoA *nodo, int tab) {
    
    if (nodo != NULL) {
        imprime(nodo->esq, tab + 2);
        printf("%d\n", nodo->chave);
        imprime(nodo->dir, tab + 2);
    }
}

TNoA *rotacaoDireita(TNoA *no) {
    TNoA *aux = no->esq;
    no->esq = aux->dir;
    aux->dir = no;
    return aux;
}

TNoA *rotacaoEsquerda(TNoA *no) {
    TNoA *aux = no->dir;
    no->dir = aux->esq;
    aux->esq = no;
    return aux;
}

TNoA *insere(TNoA *no, int chave) {
    if (no == NULL) {
        TNoA *novo = (TNoA *)malloc(sizeof(TNoA));
        novo->chave = chave;
        novo->esq = NULL;
        novo->dir = NULL;
        return novo;
    }

    if (chave < no->chave) {
        no->esq = insere(no->esq, chave);
        if (no->esq->chave == chave) {
            return rotacaoDireita(no);
        }

        if (no->esq->esq != NULL && no->esq->esq->chave == chave) {
            return rotacaoDireita(rotacaoDireita(no));
        }

        if (no->esq->dir != NULL && no->esq->dir->chave == chave) {
            return rotacaoDireita(rotacaoEsquerda(no));
        }
    } else if (chave > no->chave) {
        no->dir = insere(no->dir, chave);
        if (no->dir->chave == chave) {
            return rotacaoEsquerda(no);
        }

        if (no->dir->dir != NULL && no->dir->dir->chave == chave) {
            return rotacaoEsquerda(rotacaoEsquerda(no));
        }

        if (no->dir->esq != NULL && no->dir->esq->chave == chave) {
            return rotacaoEsquerda(rotacaoDireita(no));
        }
    }

    return no;
}

TNoA *busca(TNoA *raiz, int chave)
{
    if (raiz == NULL || raiz->chave == chave)
    {
        return raiz;
    }

    if (chave < raiz->chave)
    {
        raiz->esq = busca(raiz->esq, chave);
        raiz = rotacaoDireita(raiz);
    }
    else
    {
        raiz->dir = busca(raiz->dir, chave);
        raiz = rotacaoEsquerda(raiz);
    }

    return raiz;
}

int main(void) {

    TNoA *raiz;
    raiz = cria();
    int qt, value, x;

    printf("Insira a quantidade de valores a ser inserido na arvore:\n");
    scanf("%i", &qt);

    printf("Insira os valores:\n");
    for (int i = 0; i < qt; i++) {
        scanf("%i", &value);
        raiz = insere(raiz, value);
    }
    printf("\nOs valores foram inseridos!\n\n");

    printf("A arvore é assim:\n");
    printTree(raiz, 0);

    printf("Insira o valor a ser procurado:\n");
    scanf("%i", &x);
    raiz = busca(raiz, x);

    printf("\nA arvore é assim:\n");
    printTree(raiz, 0);

    return 0;
}