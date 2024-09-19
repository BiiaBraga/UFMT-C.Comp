#include <stdio.h>

int main(){

    //Declarando variveis
    int inicio, fim, duracao;

    //Entrada
    scanf("%d %d", &inicio, &fim);

    //loop e conta
    if (inicio > fim){
        duracao = 24 + fim - inicio;
    } else if (fim > inicio){
        duracao = fim - inicio;
    } else {
        duracao = 24;
    }

    //Saida
    printf("O JOGO DUROU %d HORA(S)\n", duracao);
}