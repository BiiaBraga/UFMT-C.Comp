#include <stdio.h>

int main(){

    //Declaracao de varaiveis
    int N, x;

    //le o valor da qtd do usuario
    scanf("%d", &N);

    //loop
    for (int i = 0; i < N; i++){
    scanf("%d", &x);

        //veririca se eh nulo
        if (x == 0){
            printf("NULL\n");

        } else if (x % 2 == 0){  //verifica se é par
            printf("EVEN ");

        } else { //verifica se eh impar
            printf("ODD ");
    
        }
        //veririca se é positivo
        if (x > 0){
            printf("POSITIVE\n");
        } else if (x < 0){
            printf("NEGATIVE\n");
        }  
    }     
}
