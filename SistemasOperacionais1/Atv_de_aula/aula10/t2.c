//bibliotecas
#include <stdio.h>
#include <pthread.h>

//variaveis globais
static volatile int contador = 0;

//mutex - mutual exclusion - exclusão mutua
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

//trabalho a ser feito pela thread
void *meu_thread(void *arg){

    for(int i = 0; i < 1e6; i++){  //1e6 = 1.000.000
        
        //tenta bloquear a região critica para a prox thread que aparecer
        pthread_mutex_lock(&mutex);

        //região critica
        contador++;

        //libera região critica para putra thread
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

//main
int main(){
    
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, meu_thread, NULL);
    pthread_create(&thread2, NULL, meu_thread, NULL);

    //esperar pelo fim das duas threads
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    printf("Valor do contador: %d\n", contador);
    
    return 0;
}   