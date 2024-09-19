#include <stdio.h>
#include <stdlib.h>

typedef struct sNoA
{
	int chave;
	char info;
	struct sNoA *esq;
	struct sNoA *dir;
} TNoA;

TNoA *abb_cria(void)
{
	return NULL;
}

void abb_imprime(TNoA *nodo, int tab)
{
	
	if (nodo != NULL)
	{

		abb_imprime(nodo->esq, tab + 2);
		printf("%d\n", nodo->chave);
		// printf("\n");
		abb_imprime(nodo->dir, tab + 2);
	}
}
TNoA *abb_busca(TNoA *no, int chave)
{
	if (no == NULL)
		return NULL;
	else if (no->chave > chave)
		return abb_busca(no->esq, chave);
	else if (no->chave < chave)
		return abb_busca(no->dir, chave);
	else
		return no;
}

TNoA *abb_insere(TNoA *no, int chave)
{
	if (no == NULL)
	{
		no = (TNoA *)malloc(sizeof(TNoA));
		no->chave = chave;
		
		no->esq = no->dir = NULL;
	}
	else if (chave < no->chave)
		no->esq = abb_insere(no->esq, chave);
	else 
		no->dir = abb_insere(no->dir, chave);
	return no;
}

TNoA *abb_exclui(TNoA *no, int chave)
{
    TNoA *end_excluido;

    //verifica se o no eh NULO
    if (no == NULL)
        return NULL;

    //verifica as chaves, assim aponfundando na arvore
    if (chave < no->chave)
        no->esq = abb_exclui(no->esq, chave);

    else if (chave > no->chave)
        no->dir = abb_exclui(no->dir, chave);

    else {
        //Nó sem filhos ou com apenas um filho
        if (no->esq == NULL)
        {
            end_excluido = no->dir;
            free(no);
            return end_excluido;
        }
        else if (no->dir == NULL)
        {
            end_excluido = no->esq;
            free(no);
            return end_excluido;
        }

        //Nó com dois filhos
        TNoA *sucessor = no->dir;
        while (sucessor->esq != NULL)
            sucessor = sucessor->esq;

        no->chave = sucessor->chave;
        no->info = sucessor->info;

        no->dir = abb_exclui(no->dir, sucessor->chave);
    }

    return no;
    
}

int main(void)
{
    TNoA *raiz;
	raiz = abb_cria();
    int qt,value,x;

    scanf("%i",&qt);

    for(int i=0; i<qt;i++){

        scanf("%i",&value);
        raiz = abb_insere(raiz,value);
    }
    scanf("%i",&x);
    raiz = abb_exclui(raiz, x);
	abb_imprime(raiz,0);

    

	return 0;
}