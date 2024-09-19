//PROBLEMA 2 - FIBONACCI

//biblioteca
#include <stdio.h>

//função principal
int main() {

//declarar variaveis
int quant, resultado;

//Le a quantidade de termos da sequencia de Fibonacci
printf ("Digite a quantidade de termos da sequencia de Fibonacci:\n");
scanf ("%d", &quant);

resultado = fibonacci (quant);

//verifica se a sequencia Fibonacci tem -1
if (resultado == -1) {
    printf ("Nao existe uma sequencia de fibonacci com esse valor!");   
    } else {
        printf ("O valor do Fibonacci de %d eh %d", quant, resultado); //imprime o resultado
}
    return 0;
}

//função
int fibonacci (int quant) {

if (quant < 0) {
    return -1;
  } else if (quant == 1 || quant == 2) {
        return 1;
     } else {
        return fibonacci (quant - 2) + fibonacci (quant - 1);
     }
}