//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//struct da arvore
struct tipo_arvore{
    char caractere;
    struct tipo_arvore *ponto;
    struct tipo_arvore *traco;
}; 
typedef struct tipo_arvore Arv;


//prototipa;áo das funções
Arv *inicializa_noh(char caractere);
void insere_morse(Arv *raiz, char caractere, char *codigo);
void le_arquivo(Arv *raiz, const char *nome_arquivo);
void imprime_arvore(Arv *raiz, char *codigo, int valor);
void traduz_morse(Arv *raiz, char *codigo_morse);
void free_arvore(Arv *raiz);

//PROTOTIPAÇÃO DAS FUNÇÕES------------------------------------------------------------------------

//função que cria e inicializa novo noh na árvore
Arv *inicializa_noh(char caractere){

    //aloca e inicializa novo noh
    Arv *novo_noh = (Arv*)malloc(sizeof(Arv));

    novo_noh->caractere = caractere;
    novo_noh->ponto = NULL;
    novo_noh->traco = NULL;
    
    return novo_noh;
}

//função que insere código morse na arvore
void insere_morse(Arv *raiz, char caractere, char *codigo){
    
    //cria noh aux que aponta para o noh atual
    Arv *noh_atual = raiz;
    int i = 0;

    while(codigo[i] != '\0'){

        if(codigo[i] == '.'){

            if(noh_atual->ponto == NULL){
                noh_atual->ponto = inicializa_noh('\0');
            }

            noh_atual = noh_atual->ponto;

        } else if(codigo[i] == '-'){

            if(noh_atual->traco == NULL){
                noh_atual->traco = inicializa_noh('\0');
            }

            noh_atual = noh_atual->traco;
        }

        i++;
    }

    noh_atual->caractere = caractere;
}

//função que le o código morse do arquivo
void le_arquivo(Arv *raiz, const char *arquivo){

    //abre o arquivo
    FILE* arq = fopen(arquivo, "r");

    //verifica se o arquivo esta vazio ou n
    if(arq == NULL){
        printf("[ERRO] nao foi possivel abrir o arquivo %s.\n", arquivo);
        return;
    }

    char linha[100];
    
    //laço que passa linha por linha do arquivo, lendo os dados e inserindo na arvore
    while(fgets(linha, sizeof(linha), arq)){
        
        char caractere;
        char codigo[100];

        //le o caracter e o código morse do arquivo
        sscanf(linha, "%c %s",&caractere, codigo);

        //insere o caracter e o código morse na arvore
        insere_morse(raiz, caractere, codigo);
    }

    //fecha o arquivo
    fclose(arq);
}

//função que imprime a árvore em pré ordem
void imprime_arvore(Arv *raiz, char *codigo, int nivel){
    
    //verifica se eh nulo
    if(raiz == NULL){
        return;
    }

    //verifica se eh \0 (espaço)
    if(raiz->caractere != '\0'){
        codigo[nivel] = '\0';
        printf("%c: %s\n", raiz->caractere, codigo);
    }

    //verifica se o código eh .
    codigo[nivel] = '.';
    imprime_arvore(raiz->ponto, codigo, nivel + 1);

    //verifica se o código eh -
    codigo[nivel] = '-';
    imprime_arvore(raiz->traco, codigo, nivel + 1);
}

//função que traduz o código morse o imprime a mensagem
void traduz_morse(Arv *raiz, char *codigo_morse){
    
    //cria noh aux que aponta para noh atual
    Arv* no_atual = raiz;

    //laço que att o ponteiro noh_atual até o espaço em imprime o caracter correspondente do código
    while(*codigo_morse != '\0'){

        if(*codigo_morse == '.'){
            no_atual = no_atual->ponto;

        }else if (*codigo_morse == '-'){
            no_atual = no_atual->traco;

        }else if (*codigo_morse == ' '){
            printf("%c", no_atual->caractere);
            no_atual = raiz;

        }else if (*codigo_morse == '/'){
            printf(" ");
        }

        codigo_morse++;
        
    }

    printf("%c", no_atual->caractere);
}

//função que deleta a árvore
void free_arvore(Arv *raiz){
    
    if (raiz == NULL){
        return;
    }

    free_arvore(raiz->ponto);
    free_arvore(raiz->traco);

    free(raiz);
}

//MAIN--------------------------------------------------------------------------------------------
int main(){

    //cabeçalho........................................................
    printf("\n\n");
    printf("          P  /_\\  P                                     \n");
    printf("         /_\\_|_|_/_\\                                   \n");
    printf("     n_n | ||. .|| | n_n         Bem vindo ao            \n");
    printf("     |_|_|nnnn nnnn|_|_|    meu código de traducao       \n");
    printf("    |" "  |  |_|  |"  " |            de código morse!    \n");
    printf("    |_____| ' _ ' |_____|                                \n");
    printf("          \\__|_|__/                                     \n");
    printf("\n\n");

    //cria a arvore....................................................
    printf("Criando arvore...\n");
    Arv* minha_arvore;
    minha_arvore = inicializa_noh('\0');

    //le o arquivo com os dados e insere na arvore.....................
    printf("Inserindo dados...\n\n");
    le_arquivo(minha_arvore, "MensagemImportanteMorse.txt");

    printf("Arvore criada com sucesso!\n\n");

    //imprime a arvore em pre ordem....................................
    char codigo[100];
    printf("Imprimindo arvore em pre-ordem:\n");
    imprime_arvore(minha_arvore, codigo, 0);                    
    printf("\n---------------------------------------------------\n\n");

    //Abre o arquivo com a mensagem que será traduzida.................
    printf("Abrindo arquivo com a mensagem a ser traduzida...\n\n");
    FILE* arquivo_mensagem = fopen("dadosTraducao.txt", "r"); 
    //verifica se o arquivo eh nulo
    if(arquivo_mensagem == NULL){
        printf("O arquivo é inexistente.\n");
        return 1; //para o código como erro
    }

    //Imprime a mensagem do arquivo (em código morse)..................
    printf("Arquivo aberto com sucesso!\n\nA mensagem em Morse eh:\n");
    char codigo_morse[1000];
    fgets(codigo_morse, sizeof(codigo_morse), arquivo_mensagem);
    printf("%s\n", codigo_morse);                        

    //imprime a mensagem do arquivo traduzida..........................
    printf("\nMensagem traduzida:\n");
    traduz_morse(minha_arvore, codigo_morse);

    //fecha o arquivo..................................................
    fclose(arquivo_mensagem);
    
    //deleta a arvore.................................................
    free_arvore(minha_arvore);

    return 0;
}

