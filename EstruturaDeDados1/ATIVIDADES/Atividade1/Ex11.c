#include <stdio.h>

int main(){

    //Declaracao de variaveis
    float valores, media, soma;
    int Qtd;

    //Inicia as variaveis com 0
    Qtd = 0;

    //loop
    for (int i = 1; i <=6; i++){

        //le o valor do usuario
        scanf("%f", &valores);

        //verifica se eh positivo e conta os positivos
        if (valores > 0){
            Qtd ++;
            
            //salva o valores na soma para q n sejam perdidos
            soma = soma + valores;
        }
    }

    //calcula a media
    media = soma / Qtd;

    //imprime
    printf("%d valores positivos\n", Qtd);
    printf("%.1f\n",media);

}