//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

//main
int main(){
    const char *nome = "minha_mem_compartilhada";
    const int SIZE = 4096;

    int pid;
    pid = fork();
    char *msg = "ola mundo";

    //cria a memória compartilhada
    int shm_fd = shm_open(nome, O_CREAT | O_RDWR, 0666);

    if(shm_fd == -1){
        perror("Erro ao criar memória compartilhada");
        exit(1);
    }

    //configura o tamanho da memória compartilhada
    ftruncate(shm_fd,SIZE);
    //mapeia a memória compartilhada
    void *ptr = mmap(0, SIZE, PROT_WRITE, MAP_SHARED, shm_fd, 0);
    sprintf(ptr, "%s", msg);
    return 0;
}