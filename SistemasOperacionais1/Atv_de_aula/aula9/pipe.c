//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

//main
int main(){
    int fd[2];

    if(pipe(fd) == -1){
        perror("pipe");
        exit(1);
    }

    int pid;
    pid = fork();

    if (pid == -1){
        perror("fork");
        exit(1);
    }

    if (pid == 0){
        char buffer[20];
        close(fd[1]);
        //Lê o pipe
        read(fd[0], buffer, sizeof(buffer));
        printf("Filhou leu: %s\n", buffer);
        //fecha o lado de leitura do pipe
        close(fd[0]);

    } else {

        char *msg= "Oi, filhao";
        close(fd[0]); //fecha o lado de leitura do pipe

        //escreve no pipe
        write(fd[1], msg, strlen(msg)+1);
        //fecha o lado de leitura do pipe
        close(fd[1]);
        wait(NULL);
    }

    return 0;

}