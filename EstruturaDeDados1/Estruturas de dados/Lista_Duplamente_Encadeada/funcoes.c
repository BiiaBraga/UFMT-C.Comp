//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//struct
struct tipo_noh{

    int valor;
    struct tipo_noh *prox;
    struct tipo_noh *ant;

};
typedef struct tipo_noh Noh;

//prototipaçao de funções
void insere_inicio(Noh**, int valor);
void insere_fim(Noh**, int valor);
void insere_pos(Noh**, int pos, int valor);
int remove_inicio(Noh**);
int remove_fim(Noh**);
int remove_pos(Noh**, int pos);
void imprime(Noh*);

//IMPLEMENTAÇÃO---------------------------------------------------

//insere no inicio...............................................
void insere_inicio(Noh **lista1, int valor){

    Noh *novo_noh;

    //insere caso a lista esteja vazia
    if (*lista1 == NULL){

        novo_noh = (Noh*) malloc (sizeof(Noh));
        *lista1 = novo_noh;
        novo_noh->prox = NULL;
        novo_noh->ant = NULL;
        novo_noh->valor = valor;

    } else {

        novo_noh = (Noh*) malloc (sizeof(Noh));
        novo_noh->prox = (*lista1);
        novo_noh->ant = NULL;
        novo_noh->valor = valor;
        (*lista1)->ant = novo_noh;
        (*lista1) = novo_noh;
    }
}

//insere no fim.....................................................
void insere_fim(Noh **lista1, int valor){

    Noh *novo_noh, *aux;

    if (*lista1 == NULL){
        insere_inicio(lista1, valor);

    } else {

        

        //att o valor do aux
        for (aux = *lista1; aux->prox != NULL; aux = aux->prox){
        
        }

        novo_noh = (Noh*) malloc (sizeof(Noh));
        novo_noh->prox = NULL;
        novo_noh->ant = aux;
        novo_noh->valor = valor;
        
        aux->prox = novo_noh;
    }
}

//insere na posição.............................................................()
void insere_pos(Noh **lista1, int pos, int valor){

    Noh *novo_noh, *aux;
    int cont = 0;

    aux = *lista1;
    novo_noh = (Noh*) malloc (sizeof(Noh));

    //laço para aux apontar para ultimo
    for (aux = *lista1; aux->prox != NULL; aux = aux->prox){
            cont++;
        }

    if (pos > cont+1){
        printf("[ERROR] NAO EH POSSIVEL INSERIR %d\n", valor);

    } else {

        cont = 0;
        aux = *lista1;

        //laço que aponta aux para a posição
        while(aux->prox != NULL && cont < pos){
            aux = aux->prox;
            cont++;
        }

        if (pos == 0){ //insere no inicio
            insere_inicio(lista1, valor);

        } else if (aux->prox == NULL && cont < pos ){ //insere no fim
            insere_fim(lista1, valor);

        } else { //insere quando for outras posicoes
        
            aux->ant->prox = novo_noh;
            novo_noh->ant = aux->ant;
            aux->ant = novo_noh;
            novo_noh->prox = aux;
            novo_noh->valor = valor;
        
        }
    }
}


//remove no inicio....................................................................
int remove_inicio(Noh **lista1){

    Noh *aux;
    int removido;

    removido = (*lista1)->valor;

    if (*lista1 != NULL){

        if ((*lista1)->prox == NULL){
            free (*lista1);
            *lista1 = NULL;

        } else { 
            aux = (*lista1);
            (*lista1) = (*lista1)->prox;
            free (aux);
            (*lista1)->ant = NULL;
        }

        return removido;
    
    } else {

        return -1;

    }
}


//remove no fim........................................................................
int remove_fim(Noh **lista1){

    Noh *aux;
    aux = *lista1;
    int removido;

    if (*lista1 != NULL) {

        if ((*lista1)->prox == NULL){
            remove_inicio(lista1);

        } else {

            //laço para achar o ultimo 
            while ((aux)->prox != NULL){
                aux = aux->prox;
            }

            removido = aux->valor;
            aux->ant->prox = NULL;
            free (aux);

            return removido;

            }

    } else {
        return -1; 
    }

    return -1;
}

//remove em qualquer posição...........................................................
int remove_pos(Noh **lista1, int pos){

    Noh *aux;
    aux = *lista1;
    int cont = 0;
    int removido;

    //laço para aux apontar para ultimo
    for (aux = *lista1; aux->prox != NULL; aux = aux->prox){
            cont++;
        }

    if (pos > cont+1){
        printf("[ERROR] POSICAO INVALIDA \n");
        return -1;

    } else {

        cont = 0;
        aux = *lista1;

        //faz o aux apontar para a posição
        while(aux->prox != NULL && cont < pos){
            aux = aux->prox;
            cont++;
        }


        if (pos == 0){
            removido = remove_inicio(lista1);

        } else if (aux->prox == NULL && cont == pos){
            removido = remove_fim(lista1);

        } else {

            aux->ant->prox = aux->prox;
            aux->prox->ant = aux->ant;
            removido = aux->valor;
            free (aux);
        }
    }

    return removido;
}

void remove_maiores(Noh **lista1, int k) {
    Noh *aux = *lista1;
    Noh *removido;

    while (aux != NULL) {
        if (aux->valor > k) {
            removido = aux;

            if (removido->ant != NULL)
                removido->ant->prox = removido->prox;
            else
                *lista1 = removido->prox;

            if (removido->prox != NULL)
                removido->prox->ant = removido->ant;

            printf("Removendo %d\n", removido->valor);
            Noh *prox = aux->prox;
            free(removido);
            aux = prox;
        } else {
            aux = aux->prox;
        }
    }
}


//imprime lista
void imprime (Noh *lista1){

    Noh *aux;

    printf ("[");

    for (aux = lista1; aux != NULL; aux = aux->prox){
        printf(" %d ", aux->valor);
    }

    printf("]\n");
}

//MAIN-------------------------------------------------------------------------------------------

int main(){

    Noh *MinhaLista;
    MinhaLista = NULL;

    insere_inicio(&MinhaLista, 3);
    insere_inicio(&MinhaLista, 7);
    insere_inicio(&MinhaLista, 9);

    //imprime(MinhaLista);

    insere_fim(&MinhaLista, 11);
    insere_fim(&MinhaLista, 5);
    insere_fim(&MinhaLista, 8);

    imprime(MinhaLista);

    insere_pos(&MinhaLista, 0, 1);  //insere na primeira pos
    insere_pos(&MinhaLista, 7, 13); //insere na ultima pos
    insere_pos(&MinhaLista, 1, 2); //insere na pos 1
    insere_pos(&MinhaLista, 8, 10); //insere na penultima pos

    imprime(MinhaLista);

    //printf("removido eh: %d\n",remove_inicio(&MinhaLista));
    //printf("removido eh: %d\n",remove_fim(&MinhaLista));
    //printf("removido eh: %d\n",remove_pos(&MinhaLista, 0));
    //printf("removido eh: %d\n",remove_pos(&MinhaLista, 6));
    //printf("removido eh: %d\n",remove_pos(&MinhaLista, 3));
    //imprime(MinhaLista);

    remove_maiores(&MinhaLista, 5);
    imprime(MinhaLista);

}