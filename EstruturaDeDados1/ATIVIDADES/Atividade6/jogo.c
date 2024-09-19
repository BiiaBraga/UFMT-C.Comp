//bibliotecas
#include "jogo.h"

//IMPLEMENTAÇÃO---------------------------------------------------

//insere casas.....................................................
void insere_casas(Noh **lista1, char id, int valor){

    Noh *novo_noh, *aux;

    if (*lista1 == NULL){

        novo_noh = (Noh*) malloc (sizeof(Noh));
        *lista1 = novo_noh;
        novo_noh->prox = NULL;
        novo_noh->ant = NULL;
        novo_noh->pontuacao = valor;
        novo_noh->id = id;

    } else {

        //att o valor do aux
        for (aux = *lista1; aux->prox != NULL; aux = aux->prox){
        
        }

        novo_noh = (Noh*) malloc (sizeof(Noh));
        novo_noh->prox = NULL;
        novo_noh->ant = aux;
        novo_noh->pontuacao = valor;
        novo_noh->id = id;
    
        
        aux->prox = novo_noh;
    }
}

//insere casas.....................................................
void insere_jogador(Noh_Jogador **lista1, char nome[20], Noh *tabuleiro){

    Noh_Jogador *novo_noh, *aux;
    int pontoInicial;

    pontoInicial = (tabuleiro)->pontuacao;

    if (*lista1 == NULL){

        novo_noh = (Noh_Jogador*) malloc (sizeof(Noh_Jogador));
        *lista1 = novo_noh;
        novo_noh->prox = NULL;
        strcpy(novo_noh->nome, nome);
        novo_noh->posicaoAtual = (tabuleiro);
        novo_noh->pontos = pontoInicial;
        novo_noh->direcao = 'f';

    } else {

        //att o valor do aux
        for (aux = *lista1; aux->prox != NULL; aux = aux->prox){
        
        }

        novo_noh = (Noh_Jogador*) malloc (sizeof(Noh_Jogador));
        novo_noh->prox = NULL;
        strcpy(novo_noh->nome, nome);
        novo_noh->posicaoAtual = (tabuleiro);
        novo_noh->pontos = pontoInicial;
        novo_noh->direcao = 'f';
        
        aux->prox = novo_noh;
    }
}

//imprime tabuleiro
void imprime_tabuleiro(Noh *lista1){

    Noh *aux;

    for (aux = lista1; aux != NULL; aux = aux->prox){
        printf("%c[%d]  ", aux->id, aux->pontuacao);
    }

}

//imprime lista
void imprime_tabuleiro_circular(Noh *lista1, int T){

    Noh *aux;
    int i = 0;

    for (aux = lista1; i < T+1; aux = aux->prox, i++){
        printf("%c[%d] ->  ", aux->id, aux->pontuacao);

        if (i == T-1) {
            printf("%c[%d]\n", aux->prox->id, aux->prox->pontuacao);
            return;
        }
    }

}

//imprime lista de jogadores
void imprime_lista_jogador(Noh_Jogador *lista1){

    Noh_Jogador *aux;

    for (aux = lista1; aux != NULL; aux = aux->prox){
        printf("%s[%c](pontos:%d)  ", aux->nome, aux->posicaoAtual->id, aux->pontos);
    }

}

//imprime lista
void imprime_lista_circular(Noh_Jogador lista1, int N){

    Noh_Jogador *aux;
    int i = 0;

    for (aux = &lista1; i < N+1; aux = aux->prox, i++){
        printf("%s[%c](pontos:%d) ->  ", aux->nome, aux->posicaoAtual->id, aux->pontos);

        if (i == N-1) {
            printf("%s[%c](pontos:%d)\n\n", aux->prox->nome, aux->prox->posicaoAtual->id, aux->pontos);
            return;
        }
    }

}

void criaTabuleiro(Noh **tabuleiro, int T){

    int i = 0;
    int pontuacao;
    char IDposicao;

    while(i < T){

        printf("Insira o ID da posição e sua pontuacao: \n");

        // limpa o buffer do teclado antes de ler o caractere
        getchar();

        scanf(" %c", &IDposicao);
        scanf("%d", &pontuacao);

        //cria as casas do tabuleiro
        insere_casas(tabuleiro, IDposicao, pontuacao);

        i++;
    }

    printf("A LISTA NAO CIRCULAR EH: \n");
    imprime_tabuleiro(*tabuleiro);

    faz_tabuleiro_circular(tabuleiro);
    printf("\n\nA LISTA CIRCULAR EH: \n");
    imprime_tabuleiro_circular(*tabuleiro, T);

}

void entrada_jogadores(Noh_Jogador **lista, int N, Noh *tabuleiro){

    int i = 0;
    char nome[20];

    while(i < N){

        printf("Insira o nome do jogador: \n");

        // limpa o buffer do teclado antes de ler o caractere
        getchar();

        scanf("\n%[^\n]", nome);

        //insere jogadores na lista
        insere_jogador(lista, nome, tabuleiro);

        i++;
    }

    printf("A LISTA NAO CIRCULAR EH: \n");
    imprime_lista_jogador(*lista);

    faz_lista_circular(*lista);
    printf("\n\nA LISTA CIRCULAR EH: \n");
    imprime_lista_circular(**lista, N);

}

void faz_tabuleiro_circular(Noh **tabuleiro){

    Noh *aux;

    if (*tabuleiro == NULL){
        printf("Nao eh possivel fazer o tabuleiro, pois nao a casas!\n");
        return;

    } else {

        //att o valor do aux ateh apontar para ultimo noh
        for (aux = *tabuleiro; aux->prox != NULL; aux = aux->prox){
        }

        //torna a lista em lista circular
        aux->prox = *tabuleiro;
        (*tabuleiro)->ant = aux;

    }
}

void faz_lista_circular(Noh_Jogador *tabuleiro){

    Noh_Jogador *aux;

    if (tabuleiro == NULL){
        printf("Nao eh possivel fazer a lista, pois nao ha jogadores!\n");
        return;

    } else {

        //att o valor do aux ateh apontar para ultimo noh
        for (aux = tabuleiro; aux->prox != NULL; aux = aux->prox){
        }

        //torna a lista em lista circular
        aux->prox = tabuleiro;

    }
}

int sorteiaDado(){

    int num = rand() % 6;

    return num;
}

void atualizaPosFrente(Noh_Jogador** jogador, int numJogada){

    //(*jogador)->posicaoAtual;

    for(int i = 0; i < numJogada; i++){
        (*jogador)->posicaoAtual = (*jogador)->posicaoAtual->prox;
    }
}

void atualizaPosAtras(Noh_Jogador** jogador, int numJogada){

    //*jogador->posicaoAtual;

    for(int i = 0; i < numJogada; i++){
        (*jogador)->posicaoAtual = (*jogador)->posicaoAtual->ant;
    }
}

//MAIN-------------------------------------------------------------------------------------------

int main(){

    int T, N;

    //cria o tabuleiro........................................................
    printf("CRIACAO DO TABULEIRO!\n");
    printf("Insira a quantidade de casas do tabuleiro: ");
    scanf("%d", &T);

    Noh *Tabuleiro;
    Tabuleiro = NULL;

    criaTabuleiro(&Tabuleiro, T);
    printf("TABULEIRO CRIADO!\n\n");

    //cria os jogadores......................................................
    printf("Insira a quantidade de jogadores:\n");
    scanf("%d", &N);

    Noh_Jogador *lista_jogadores;
    lista_jogadores = NULL;
    entrada_jogadores(&lista_jogadores, N, Tabuleiro);


    //inicia o jogo..........................................................
    Noh_Jogador *aux = lista_jogadores;
    int qtdJogando = N;

    srand(time(NULL));

    printf("JOGO INICIADO!\n\n ");

    int cont = 0;
    
    //verifica a quantidade de pessoas jogando, quando a qtd for = 1, o jogo acaba e temos um ganhador
    while((qtdJogando > 1) && (cont <= 100)){
    //while((qtdJogando > 1)){   

        printf("Partida %d!\n\n", cont);

        //verifica se o jogador esta no jogo ou ja perdeu
        if (aux->pontos > 0){
            
            //joga o dado de forma aleatoria
            int jogada = sorteiaDado();

            //verifica se direcao da jogada eh para frente
            if(aux->direcao == 'f'){
                //atualiza posição andando para frente
                atualizaPosFrente(&aux, jogada);

            } else {//jogada eh para atras
                //atualiza posição andando para atras
                atualizaPosAtras(&aux, jogada);
            }

            //verifica se a pontucao é positiva ou negativa para mudar a direção da prox jogada deste jogador
            if (aux->posicaoAtual->pontuacao > 0){
                aux->direcao = 'f';
            } else {
                aux->direcao = 'a';
            }

            //atualiza os pontos do jogador
            aux->pontos = (aux->pontos) + (aux->posicaoAtual->pontuacao);

            printf("O jogador %s andou %d casas, recebeu %d pontos e sua nova pontuação eh %d\n", aux->nome, jogada, aux->posicaoAtual->pontuacao, aux->pontos);

            //verifica se o jogador perdeu
            if ((aux->pontos) < 0){
                printf("Este Jogador perdeu!\n\n");
                qtdJogando --;
            } else {
                printf("Este jogador continua jogando\n\n");
            }
            aux = aux->prox;
             
        } else { //else para jogadores q ja perderam serem pulados
            aux= aux->prox;
        }

        //imprime as informacoes do ganhador
        //caso q jogador ganha por ser o ultimo
        if(qtdJogando == 1){

            for(aux = lista_jogadores; aux->pontos < 0; aux = aux->prox){
                
            }

            printf("O jogador %s ganhou!! Ele foi o ultimo! Sua pontuação foi %d\n", aux->nome, aux->pontos);
            printf("Jogo acabou!\n");
        }

        cont++;
        
    }
    

    //caso que o jogador ganha por ter a maior pontuação
    if(cont == 101){

        Noh_Jogador *maiorPont = NULL;
        aux = lista_jogadores;

        for (int i = 0; i < N; i++){

            if(aux->pontos > aux->prox->pontos){
                maiorPont = aux;
                aux = aux->prox;
            }
        }

        printf("O jogador %s ganhou!! Sua pontuacao foi a maior! Sua pontuação foi %d\n", maiorPont->nome, maiorPont->pontos);
        printf("Jogo acabou!\n");

    }
}

