#include <stdio.h>

int main(){

    //Declarando variaveis
    float salario, imposto;

    //Entrada
    scanf("%f", &salario);

    //faz a conta para cada salario e imprime
    if (salario > 0 && salario < 2000.0){
        imposto = 0;
        printf("Isento\n");
    } else if (salario > 2000.1 && salario < 3000.0){
        imposto = ((salario - 2000.0) * 0.08);
        printf("R$ %.2f\n", imposto);
    } else if (salario > 3000.1 && salario < 4500.1){
        imposto = ((salario - 3000.0) * 0.18) + (1000.0 * 0.08);
        printf("R$ %.2f\n", imposto);
    } else if (salario > 4500.1){
        imposto = ((salario - 4500.0 )* 0.28) + (1500 * 0.18) + (1000.0 * 0.08);
        printf("R$ %.2f\n", imposto);
    }

}