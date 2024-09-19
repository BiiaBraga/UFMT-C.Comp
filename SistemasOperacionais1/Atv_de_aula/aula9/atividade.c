//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

//main
int main(){

    int pid;
    pid = fork();

    if (pid == -1){
        perror("fork");
        exit(1);
    }

    if (pid == 0){

        int num = 7;
        while(n > 1){
            if (num % 2 == 0){ //é par
                num = num/2;
            } else {
                num = (3*num + 1);
            }
        }

        num = sprintf (ptr, "%d", num);
        ptr += count;
    
    } else {
        wait(NULL);

        //cria a memória compartilhada
        int shm_fd = shm_open(nome, O_RDONLY, 0666);

        if(shm_fd == -1){
            perror("Erro ao criar memória compartilhada");
            exit(1);
        }

        //mapeia a memória compartilhada
        void *ptr = mmap(0, SIZE, PROT_READ, MAP_SHARED, shm_fd, 0);

        //le a memória compartilhada
        printf("%s\f", (char*)ptr);

        //desfaz o compartilhamento da memória
        shm_unlink(nome);
        
        return 0;
        
    }

    return 0;

}