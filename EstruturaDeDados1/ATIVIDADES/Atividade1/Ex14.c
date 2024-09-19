#include <stdio.h>

//função principal
int main(){

    //declarando variaveis
    int X ,Y, j;

    //Inicializa j com 0
    j = 0;

    //le os valores X e Y
    scanf("%d %d",&X,&Y);

    //verifica se eh possivel
    if((1 < X <20) && (Y < 100000)){

        //laço
        for(int i = 1; i <= Y; i++){
            j++; //incrementa para q seja possivel verificar se eh igual a X
        
            if(j == X){
                printf("%d\n", i);
                j = 0; //j volta ser 0 para reniciar a verificacao se eh igual a X
            } else {
                printf("%d ", i);
            }

        }//fim do for
    }//fim do if
}//fim da main