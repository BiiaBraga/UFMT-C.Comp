//bibliotecas
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>

/**
 * @brief executa o programa ls
 * 
 * @return int 
 */
//main
int main(){
    int pid = fork();

    if (pid < 0){
        fprintf(stderr, "fork falho!\n");
        exit(1);

    } else if (pid == 0){
        //filho. Executa o programa ls
        execlp("/bin/ls", "meu-ls", "-l", NULL);
        printf("Isso não será impresso!\n");
    
    } else {
        //pai 
        wait(NULL); //esperando o filho terminar
        printf("Filho terminou!\n");
    }

}