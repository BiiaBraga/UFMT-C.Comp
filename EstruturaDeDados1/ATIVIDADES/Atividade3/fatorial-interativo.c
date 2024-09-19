//PROBLEMA 1 POR INTERATIVIDADE

//bibliotecas
#include <stdio.h>
#include <stdlib.h>


//função principal
int main() {

//declarar variaveis
 int fatorial, cont, resposta;

 resposta = 1;

//le o número para o fatorial
printf("Digite um numero: ");
scanf("%d", &fatorial);

//confere se o fatorial é negativo 
if (fatorial < 0)
    printf("Por favor digite um numero maior ou igual a 0!");
    else {
        for (cont = 1; cont <= fatorial; ++cont) { //laço que calcula o fatorial
             resposta = resposta * cont;
        }
        printf("Fatorial de %d eh %d", fatorial, resposta); //imprime o fatorial
    }

    return 0;
}
