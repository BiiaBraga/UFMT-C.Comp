//bibliotecas
#include "TabHash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//IMPLEMENTACAO-----------------------------------------------------------------------
//inicializa a tabela hash
void InicializaTabHash(tabHash *Tab, int capacidade){

    Tab->capacidade =  capacidade;
    Tab->tabela = (Dado**) malloc(sizeof(Dado*)*capacidade);

    int i;
    for (i=0; i<capacidade; i++){
        Tab->tabela[i] = NULL;
    }

}


// Função para gerar um arquivo com valores e suas respectivas chaves
void gerarArquivo(int numElementos, int tipo, const char* nomeArquivo) {
    
    FILE* arquivo = fopen(nomeArquivo, "w");
    
    if (arquivo == NULL) {
        printf("Erro ao criar o arquivo %s\n", nomeArquivo);
        return;
    }
    
    srand(time(NULL)); // Inicializa a semente para números aleatórios
    
    for (int i = 0; i < numElementos; ++i) {
        
        int valor, chave;

        // Gere um valor aleatório
        valor = rand() % 1000; // Altere o intervalo conforme necessário
        
        //calcula a chave
        if (tipo == 1){
            chave = (valor * 2) % 1023; //chave é par
        } else if (tipo == 2){
            chave = (valor %1023);  //chave sem restrições
        }
        
        // Escreva o par valor-chave no arquivo
        fprintf(arquivo, "%d %d\n", chave, valor);
    }
    
    fclose(arquivo);
    printf("Arquivo gerado com sucesso: %s\n", nomeArquivo);
}

//usa a chave para calcular o indice
int funcHash(tabHash Tab, int chave){

    return(int) chave % Tab.capacidade;
}

//insere dados na tabela hash
void insereTabHash(tabHash *Tab, int chave , int dado){

    int indiceTab;
    Dado *novoDado;

    //Identifica a posicao onde o dado deve ser armazenado
    indiceTab = funcHash(*Tab, chave);

    //aloca um novo noh na memoria
    novoDado = (Dado*) malloc(sizeof(Dado));
    novoDado->chave = chave;
    novoDado->dado = dado; //armazena o valor

    //Faz com que o proximo do novo noh aponte para a lista se a posicao estiver vazia, irah apontar pa5ra NULL
    //Se a posicao tiver valor(colisao), insere no inicio
    novoDado->prox = Tab->tabela[indiceTab];
    Tab->tabela[indiceTab] = novoDado;

}

// Função para ler pares chave-valor de um arquivo e inseri-los na tabela hash
void lerEInserirArquivoNaTabHash(tabHash* Tab, const char* nomeArquivo) {
    
    FILE* arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return;
    }

    int chave, dado;
    while (fscanf(arquivo, "%d %d", &chave, &dado) == 2) {
        insereTabHash(Tab, chave, dado);
    }

    fclose(arquivo);
}

//retorna o dado a partir da chave
Dado *buscaTabHash(tabHash Tab, int chave){

    int indiceDado;
    Dado *aux;

    indiceDado = funcHash(Tab, chave);
    //Verifica se a posicao na tabela estah vazia
    if(Tab.tabela[indiceDado] == NULL){
        return NULL;
    } else { //Se a posicao tem dado, busca pela chave
        aux = Tab.tabela[indiceDado];
        while(aux != NULL){
            if (aux->chave == chave){
                return aux;
            } else {
                aux = aux->prox;
            }
        }
        return NULL;
    }

}

/*//imprime a tabela hash
void imprimeTabHash(tabHash Tab){

    int i;
    char string[100], str_aux[100];
    Dado *aux;
    printf("Tabela HASH:\n\tCapacidade da tabela = %d\n\tTabela: [", Tab.capacidade);
    for (i=0; i<Tab.capacidade; i++){
        if(Tab.tabela[i] == NULL){
            printf("* ");
        } else {
            aux = Tab.tabela[i];
            sprintf(string, "{");
            while(aux != NULL){
                sprintf(str_aux, "%d%d",aux->chave, aux->dado);
                strcat(string, str_aux);
                aux = aux->prox;
            }
            strcat(string,"}");
            printf("%s",string);
        }
    }
    printf("]\n");
}*/

//função que imprime a tabela hash
void imprimeTabHash(tabHash Tab){

    int i;
    Dado *aux;

    printf("Tabela HASH:\nCapacidade da tabela = %d\n\n", Tab.capacidade);

    for (i=0; i<Tab.capacidade; i++){
        
        aux = Tab.tabela[i];
        printf("indice(%d): ", i);

        while(aux != NULL){
            printf("[%d] ", aux->dado);
            aux = aux->prox;
        }

        printf("\n\n");
    }
}

//MAIN--------------------------------------------------------------------
int main(){

    gerarArquivo(1000, 1, "ArquivoDeElementos");

    tabHash minhaTabHash;
    InicializaTabHash(&minhaTabHash, 100);

    lerEInserirArquivoNaTabHash(&minhaTabHash, "ArquivoDeElementos");

    imprimeTabHash(minhaTabHash);

}