//bibliotecas
#include "jogo.h"

//IMPLEMENTAÇÃO-----------------------------------------------------------------------
//insere valor na arvore
void insereArvBin(Noh **noh, int valor){

    Noh *novo_noh;
    
    //verifica se vai criar a raiz ou nao
    if(*noh==NULL){
        
        novo_noh = (Noh *) malloc(sizeof(Noh));
        novo_noh->dado = valor;
        novo_noh->esq = NULL;
        novo_noh->dir = NULL;
        (*noh) = novo_noh;

    } else {

        if(valor < (*noh)->dado){
            insereArvBin(&(*noh)->esq, valor);
        } else {
            insereArvBin(&(*noh)->dir, valor);
        }
    }
}

//função que gera num aleatorios na arvore
int geraNumAleatorio(){

    int numero;

    //gera numero != 0
    numero =  1 + rand() %29; 

    printf("O numero inserido foi %d\n", numero);

    return numero;
}

//imprime
void imprime(Noh *arv1) { 
    
    //imprime se a arvore n for nula
    if (arv1 != NULL) {

        printf("[%d] ", arv1->dado);
        imprime(arv1->esq);
        imprime(arv1->dir); 

    } 
}

//inicializa as informacoes inciais dos jogadores
void iniciaJogadores(Jogador *jogador1, Jogador *jogador2, Noh *arv){

    jogador1->posicao = arv;
    jogador1->pontos = 0; 
    jogador1->status = 1;
    jogador2->posicao = arv;
    jogador2->pontos = 0; 
    jogador2->status = 1;

}

//realiza as jogadas
void jogada(Noh *arv, Jogador *jogador1){

    int direcao;
    int contador = 0;
    
    while((contador != 3) && (jogador1->status == 1)){ 

        //pede para o usuario inserir a direcao
        printf("Digite '1' para esquerda e '2' para direita:\n");
        printf("Digite a %dº direcao: ", contador+1);
        scanf("%d", &direcao);
    
        //obriga o usuario a escolher uma opcao valida
        if((direcao != 1) && (direcao != 2)){

            while ((direcao != 1) && (direcao != 2)) { 
                printf("\nDigite um valor válido: ");
                scanf("%d", &direcao);                      
            }   
        }

        //atualiza posicao e pontos
        if(direcao == 2) {
            jogador1->posicao = jogador1->posicao->dir;

            if (jogador1->posicao != NULL) {
            jogador1->pontos = (jogador1->pontos) + (jogador1->posicao->dado);

            printf("\n\nEsse jogador recebeu %d pontos!\n", jogador1->posicao->dado);
            printf("Tem um total de %d pontos\n", jogador1->pontos);
            printf("Continua no jogo\n\n");
            printf(".-.-.-.-.-.-.-.-.-.-.-.-.-.-\n\n");
            contador ++;
            
            } else {
                printf("O jogador caiu em uma posicao nula e parou!\n");
                printf("Sua pontuação foi de %d!\n\n", jogador1->pontos);
                printf(".-.-.-.-.-.-.-.-.-.-.-.-.-.-\n\n");
                contador = 3;
                jogador1->status = 0;
            }

        } else {
            jogador1->posicao = jogador1->posicao->esq;

            if (jogador1->posicao != NULL) {
            jogador1->pontos = (jogador1->pontos) + (jogador1->posicao->dado);

            printf("\n\nEsse jogador recebeu %d pontos!\n", jogador1->posicao->dado);
            printf("Tem um total de %d pontos\n", jogador1->pontos);
            printf("Continua no jogo\n\n");
            printf(".-.-.-.-.-.-.-.-.-.-.-.-.-.-\n\n");
            contador ++;

            } else {
                printf("O jogador caiu em uma posicao nula e parou!\n");
                printf("Sua pontuação foi de %d!\n\n", jogador1->pontos);
                printf(".-.-.-.-.-.-.-.-.-.-.-.-.-.-\n\n");
                jogador1->status = 0;
            }
        }  
    }
}

//avaliza a pontuacao dos jogadores
void avaliaPontos(Jogador *jogador1, Jogador *jogador2){

    //verifica se os dois perderam
    if (jogador1->status == 0 && jogador2->status == 0){
        printf("Os dois jogadores perderam!\n");

    //verifica se os dois continuam no jogo
    } else if (jogador1-> status == 1 && jogador2->status == 1){

        if (jogador1->pontos > jogador2->pontos){
        printf("\nJogador 1 ganhou!!\n");
        printf("Total de pontos:\nJogador 1: %d\nJogador 2: %d\n",jogador1->pontos,jogador2->pontos);
        } 

        if (jogador2->pontos > jogador1->pontos){
            printf("\nJogador 2 ganhou!!\n");
            printf("Total de pontos:\nJogador 1: %d\nJogador 2: %d\n",jogador1->pontos,jogador2->pontos);
        }

        if (jogador1->pontos == jogador2->pontos) {     
            printf("\nEmpate!\n");
            printf("Total de pontos:\nJogador 1: %d pontos\nJogador 2: %d pontos\n",jogador1->pontos,jogador2->pontos);
        }
    
    } else {

        if (jogador1->status == 1) {

            printf("\nJogador 1 ganhou!!\n");
            printf("Total de pontos:\nJogador 1: %d\nJogador 2: %d\n",jogador1->pontos,jogador2->pontos);

        } else {

            printf("\nJogador 2 ganhou!!\n");
            printf("Total de pontos:\nJogador 1: %d\nJogador 2: %d\n",jogador1->pontos,jogador2->pontos);

        }
    }
}

//menu inicial
int menuInicial(){

    int escolhaMenuInicial;

    printf("\nEscolha uma opcao abaixo:\n\n");
    
    printf("          ☆┌─┐　─┐☆                                   \n");
    printf("        　 │▒│ /▒/                                     \n");
    printf("         　│▒│/▒/                                      \n");
    printf("         　│▒ /▒/─┬─┐                                  \n");
    printf("         　│▒│▒|▒│▒│        1. Iniciar jogo.           \n");
    printf("          ┌┴─┴─┐-┘─┘        2. Fechar jogo.            \n");
    printf("          │▒┌──┘▒▒▒│                                   \n");
    printf("          └┐▒▒▒▒▒▒┌┘                                   \n");
    printf("         　└┐▒▒▒▒┌┘                                    \n");
    printf("\n\n");

    scanf("%d", &escolhaMenuInicial);

    while (escolhaMenuInicial > 2 || escolhaMenuInicial < 1){
        printf("\nOpção invalida, tente novamente!\n");
        scanf("%d", &escolhaMenuInicial);
    }

    return escolhaMenuInicial;
}

//MAIN---------------------------------------------------------------------------------

int main(){

    //cabeçalho do jogo
    printf("\n\n");
    printf("          P  /_\\  P                               \n");
    printf("         /_\\_|_|_/_\\                             \n");
    printf("     n_n | ||. .|| | n_n         Bem vindo ao      \n");
    printf("     |_|_|nnnn nnnn|_|_|    meu jogo de escolhas!  \n");
    printf("    |" "  |  |_|  |"  " |                          \n");
    printf("    |_____| ' _ ' |_____|                          \n");
    printf("          \\__|_|__/                               \n");
    printf("\n\n");

    int escolha = menuInicial();

    while(escolha == 1){

        printf("JOGO INICIADO!\n\n");
        Noh *minha_arv_bin;
        minha_arv_bin = NULL;

        int i;
        int numAleatorio;

        //insere numero na arvore binaria
        printf("Inserindo 15 valores na arvore...\n");

        //semente
        srand(time(NULL));

        for(i = 0; i < 15; i ++){
            numAleatorio = geraNumAleatorio();
            insereArvBin(&minha_arv_bin, numAleatorio);
        }

        printf("\nA arvore eh:\n");
        imprime(minha_arv_bin);
        printf("\n--------------------------------------------------------\n\n");

        //Inicializa os jogadores
        printf("CRIANDO OS DOIS JOGADORES!\n");
        Jogador jogador1;
        Jogador jogador2;
        iniciaJogadores(&jogador1, &jogador2, minha_arv_bin);
        printf("Jogador 1 (%d pontos) e jogador 2 (%d pontos) criados!\n", jogador1.pontos, jogador2.pontos);
        printf("--------------------------------------------------------\n\n");

        printf("JOGADAS DO JOGADOR 1: \n\n");
        //faz jogada do primeiro jogador
        jogada(minha_arv_bin, &jogador1);
        printf("--------------------------------------------------------\n\n");

        printf("JOGADAS DO JOGADOR 2: \n");
        //faz jogada do segundo jogador
        jogada(minha_arv_bin, &jogador2);
        printf("--------------------------------------------------------\n\n");

        printf("AVALIZANDO VENCEDOR!\n\n");
        avaliaPontos(&jogador1, &jogador2);
        printf("--------------------------------------------------------\n\n");

        escolha = menuInicial();
    
    } 
      
    printf("JOGO FECHADO!\n\n");
    return 1;
}

