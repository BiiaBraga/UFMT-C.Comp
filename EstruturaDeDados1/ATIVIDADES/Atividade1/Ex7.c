#include <stdio.h>

int main(){

    //Declarando variaveis
    int codigo, qtd;
    float preco, total;

    //Entrada
    scanf("%d %d",&codigo,&qtd);

    //switch para ver o preço pelo codigo
    switch(codigo){
        case 1:
            preco = 4.00;
            break;
        case 2:
            preco = 4.50;
            break;
        case 3:
            preco = 5.00;
            break;
        case 4:
            preco = 2.00;
            break;
        case 5:
            preco = 1.50;
            break;

    }

    //Faz a conta

    total = qtd * preco;

    //Saida
    printf("Total: R$ %.2f\n", total);
}