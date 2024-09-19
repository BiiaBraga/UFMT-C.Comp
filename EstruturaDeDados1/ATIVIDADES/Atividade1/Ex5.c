#include <stdio.h>

int main(){

    //Declarando variaveis
    int A,B,C,D;

    //le os valores do usuario
    scanf("%d %d %d %d",&A, &B, &C, &D);

    //faz comparaçoes
    if (B>C && D>A && (C+D)>(A+B) && C>0 && D>0 && A%2==0){

        printf("Valores aceitos\n");

    } else {

        printf("Valores nao aceitos\n");    }
}