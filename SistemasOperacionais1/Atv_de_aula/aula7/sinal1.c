//bibliotecas
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

//sig_handler
void sig_handler(int signo){
    //printf("Recebi o sinal: %d\n", signo);
    printf("TEMPO ESGOTADO!\n");
    exit(0);
}

//main
int main (){

    alarm(5);
    signal(SIGTERM, sig_handler); //pelo kill
    signal(SIGINT, sig_handler); //pelo ctrl+c
    signal(SIGALRM, sig_handler); //pelo alarme
    
    while(1){
        printf("Olá\n");
        sleep(1);
    }

}