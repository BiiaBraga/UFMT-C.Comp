

//bibliotecas
#include "arvore_m_filhos.h"
#include <stdio.h>
#include <stdlib.h>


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


void percursoPreOrdemMFilhos(ArvM *arv){

    int i;
    
    if (arv != NULL){

        for (i=0; i<arv->cont; i++)
            printf("[%d]",arv->valores[i]);
            
        for(i=0; i<= arv->cont; i++)
            percursoPreOrdemMFilhos(arv->filhos[i]);
    }
}


//MAIN---------------------------------------------------------------------------------------------------
int main() {

    ArvM *minhaArv;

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


    //imprime em  pre ordem (linha) 
    printf("Impressão em pré ordem (linha): \n");
    printf("[");
    percursoPreOrdemMFilhos(minhaArv);
    printf("]\n");

}