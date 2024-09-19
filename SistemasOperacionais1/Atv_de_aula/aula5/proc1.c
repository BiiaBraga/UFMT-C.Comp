//bibliotecas
#include <stdio.h>
#include <unistd.h>

//main
int main(){

    printf ("Meu PID: %d\n", getpid());
    int pid = fork(); //cria um processo

    if (pid == 0){  //processo filho
        printf ("Processo filho <meu pid:%d>\n", getpid());
    } else {    //processo pai
        printf ("Pai! <meu pid:%d>\n", getpid());
        //A variavel pid é o PID do filho
        printf ("PID do filho:%d\n", pid);
    }

    printf("FIM\n");
    return 0;

}