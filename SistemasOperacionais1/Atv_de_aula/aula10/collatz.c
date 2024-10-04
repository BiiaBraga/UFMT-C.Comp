//biblioteca
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

//variaveis globais
char buffer[50];

void *compute_collatz(void *arg){
    int count;
    char *ptr = buffer;
    int num = *(int*)arg;

    while(num>1){

        if(num%2 == 0){
            num = num/2;
        } else {
            num = 3*num+1;
        }

        count = sprintf(ptr,"%d ", num);
        ptr += count;
    }
    return 0;
}

//main
int main(){

    int num;
    printf("Qual o numero que vc deseja fazer o collatz: ");
    scanf("%d", &num);

    pthread_t thread1;
    pthread_create(&thread1, NULL, compute_collatz , &num);

    //esperar pelo fim das duas threads
    pthread_join(thread1, NULL);

    printf("A sequencia de collatz é: [%s]\n", buffer);

    return 0;
}
