//bibliotecas
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>  
 
// Executa o programa ls

//main
int main() { 
    int pid = fork();
    int status;
 
    if (pid < 0) {
        fprintf(stderr, "Fork falhou\n");
        exit(1);
    }
    else if (pid == 0) {
        //filho. Compila o programa olamundo.c
        // execlp("/bin/ls", "meu-ls", "-l", NULL);
        execlp("gcc", "gcc", "olamundo.c", "-o", "olamundo", NULL);
    }
    else {
        // pai 
        wait(&status); // espera o filho terminar
        
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0){
            //O filho compilou o programa olamundo com sucesso
            execlp("./olamundo", "olamundo", NULL); //Executar o programa olamundo
        
        } else {
            printf("Erro ao compilar o programa 1");
        }    
    }
}