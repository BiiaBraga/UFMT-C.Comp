//bibliotecas
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>

/**
 * @brief executa o programa date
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
        //filho. 

        close(1); //fecha a saída padrão
        open("saida.txt", O_CREAT|O_WRONLY|O_TRUNC, 0544);

        execlp("/bin/ls", "meu-ls", NULL);
        printf("Isso não será impresso!\n");
    
    } else {
        //pai 
        wait(NULL); //esperando o filho terminar
        printf("Filho terminou!\n");
    }

}