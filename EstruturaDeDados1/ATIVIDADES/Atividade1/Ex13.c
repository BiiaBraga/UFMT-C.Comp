#include <stdio.h>

int main(){

    //Declarando varaiveis
    int N;

    //le a qtd do usuario
    scanf("%d",&N);

    // loop
    for(int i = 1; i <= N*4; i +=4){
        printf("%d ", i);
        printf("%d ", i + 1);
        printf("%d ", i + 2);
        printf("PUM\n");
    }
}