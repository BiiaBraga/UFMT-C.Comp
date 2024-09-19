#include <stdio.h>

int main (){

    //declarando variaveis
    int X;
    float Y;

    //entradas do usuario
    scanf("%d", &X);
    scanf("%f", &Y);

    //faz a conta e imprime
    printf("%.3f km/l\n", X/Y);

}