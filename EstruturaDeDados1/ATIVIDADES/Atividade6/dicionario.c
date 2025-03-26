//bibliotecas
#include "dicionario.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//contantes
#define MAX_WORD 46
#define MAX_DEF 300 

//IMPLEMENTACAO-----------------------------------------------------------------------
//inicializa a tabela hash
void InicializaDicionario(Dicionario *Tab, int capacidade){

    Tab->capacidade =  capacidade;
    Tab->tabela = (Dado**) malloc(sizeof(Dado*)*capacidade);

    int i;
    for (i=0; i<capacidade; i++){
        Tab->tabela[i] = NULL;
    }
}

//usa a chave para calcular o indice
int funcHash(Dicionario Tab, char palavra [MAX_WORD]){

    int indice = 0;
    int i;
    int tamanho = strlen(palavra);

    for(i = 0; i < tamanho; i++){
        indice += palavra[i] * 11;
    }

    indice = indice % Tab.capacidade;

    return(int) indice;
}

//insere dados na tabela hash
void inserePalavra(Dicionario *Tab, char palavra [MAX_WORD], char definicao [MAX_DEF]){
    
    int indiceTab;
    Dado *novoDado;

    //Identifica a posicao onde o dado deve ser armazenado
    indiceTab = funcHash(*Tab, palavra);

    //aloca um novo noh na memoria
    novoDado = (Dado*) malloc(sizeof(Dado));
    strcpy(novoDado->palavra, palavra);
    strcpy(novoDado->definicao, definicao); 

    //Faz com que o proximo do novo noh aponte para a lista se a posicao estiver vazia, irah apontar pa5ra NULL
    //Se a posicao tiver valor(colisao), insere no inicio
    novoDado->prox = Tab->tabela[indiceTab];
    Tab->tabela[indiceTab] = novoDado;

}

//retorna o dado a partir da chave
Dado *buscaPalavra(Dicionario Tab, char palavra[MAX_WORD]){

    int indiceDado;
    Dado *aux;

    indiceDado = funcHash(Tab, palavra);

    //Verifica se a posicao na tabela estah vazia
    if(Tab.tabela[indiceDado] == NULL){
        printf("Nao foi possivel encontrar essa palavra no dicionario!\n");
        return NULL;

    } else { //Se a posicao tem dado, busca pela palavra

        aux = Tab.tabela[indiceDado];

        while(aux != NULL){

            if (strcmp(aux->palavra, palavra) == 0){
                return aux;

            } else {
                aux = aux->prox;
            }
        }
        
        printf("Nao foi possivel encontrar essa palavra no dicionario!\n");
        return NULL;
    }
}

//imprime dicionario
void imprimeDicionario(Dicionario Tab){

    int i;
    Dado *aux;

    printf("DICIONARIO:\nCapacidade do dicionario = %d\n\n", Tab.capacidade);

    for (i=0; i<Tab.capacidade; i++){
        
        aux = Tab.tabela[i];
        printf("indice(%d): ", i);

        while(aux != NULL){
            printf("%s -->  %s \n", aux->palavra, aux->definicao);
            aux = aux->prox;
        }

        printf("\n\n");
    }
}

//menu inicial
int menuInicial(){

    int escolhaMenuInicial;

    printf("\nEscolha uma opcao abaixo:\n\n");
    
    printf("          ☆┌─┐　─┐☆                                   \n");    
    printf("        　 │▒│ /▒/                                     \n");
    printf("         　│▒│/▒/                                      \n");
    printf("         　│▒ /▒/─┬─┐       1. Adicionar palavra nova. \n");
    printf("         　│▒│▒|▒│▒│        2. Buscar palavra.         \n");
    printf("          ┌┴─┴─┐-┘─┘        3. Fechar Dicionario.      \n");
    printf("          │▒┌──┘▒▒▒│                                   \n");
    printf("          └┐▒▒▒▒▒▒┌┘                                   \n");
    printf("         　└┐▒▒▒▒┌┘                                    \n");
    printf("\n\n");

    scanf("%d", &escolhaMenuInicial);

    while (escolhaMenuInicial > 3 || escolhaMenuInicial < 1){
        printf("\nOpção invalida, tente novamente!\n");
        scanf("%d", &escolhaMenuInicial);
    }

    return escolhaMenuInicial;
}

//MAIN--------------------------------------------------------------------
int main(){

    //cabeçalho do jogo
    printf("\n\n");
    printf("          P  /_\\  P                               \n");
    printf("         /_\\_|_|_/_\\                             \n");
    printf("     n_n | ||. .|| | n_n         Bem vindo ao      \n");
    printf("     |_|_|nnnn nnnn|_|_|        meu dicionario!    \n");
    printf("    |" "  |  |_|  |"  " |                          \n");
    printf("    |_____| ' _ ' |_____|                          \n");
    printf("          \\__|_|__/                               \n");
    printf("\n\n");

    int escolha = menuInicial();
    Dicionario meuDicionario;
    InicializaDicionario(&meuDicionario, 300);

    while(escolha != 3){

        if(escolha == 1){

        char palavraNova [MAX_WORD]; 
        char definicao [MAX_DEF];

        printf("\nInsira a palavra a ser adicionada no dicionario: \n");
        scanf("\n%[^\n]", palavraNova);

        printf("\nInsira a definiçao da palavra '%s':\n", palavraNova);
        scanf("\n%[^\n]", definicao);

        inserePalavra(&meuDicionario, palavraNova, definicao);
        printf("\n\nPalavra inserida no dicionario!\n\n");

        escolha = menuInicial();

        } else {

            char palavra [MAX_WORD]; 

            printf("Insira a palavra a ser buscada no dicionario: \n");
            scanf("\n%[^\n]", palavra);
            printf("\nBuscando palavra...\n");

            Dado *aux = buscaPalavra(meuDicionario, palavra);

            if (aux != NULL){
                printf("%s -->  %s \n", aux->palavra, aux->definicao);
            }

            escolha = menuInicial();

        }
    }

    //imprimeDicionario(meuDicionario);

    printf("Dicionario fechado!\n\n");

}
