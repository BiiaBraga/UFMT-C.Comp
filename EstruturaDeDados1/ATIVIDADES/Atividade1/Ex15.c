#include <stdio.h>

int main(){

    //Declarando variaveis
    int num, qtd;
    double media, soma;

    //inicializa qtd e soma em 0
    qtd = 0;
    soma = 0;

    //laco
    for(int i = 0; num >= 0; i++){
        scanf ("%d", &num);

        if(num > 0){
            soma = soma + (double)num;
            qtd++;
        } else {
            break;
        }
    }

    //calcula a media
    media = soma / qtd;

    //imprime
    printf("%.2lf\n", media);

    return 1;
}