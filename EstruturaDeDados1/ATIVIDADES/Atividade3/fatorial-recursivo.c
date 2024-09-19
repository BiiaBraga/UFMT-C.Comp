//PROBLEMA 1 POR RECURSIVIDADE

//bibliotecas
include <stdio.h>

//função principal
int main () {
    
//declara variavel    
int fat;

//Le o valor para fatorial
printf("Insira um numero maior ou igual a 0 para ser fatorado:\n");
scanf("%d", &fat);

    printf("\nO Fatorial eh:%d\n",fatorial (fat));
    
    system("pause");
}

int fatorial (int i){
    if(i == 1)
        return 1;
    else
        return i * fatorial (n-1);
    
}