//código para tratamento de exceções
#include "proc.h"
#include "riscv.h"
#include "defs.h"
#include "memlayout.h"

void mtrap(uint64 tval, uint64 mcause, trap_frame_t *tf){

    uint16 cause;
    uint64 *mtimecmp = (uint64*)CLINT_MTIMECMP(0);   

    if((long)mcause > 0){

        //exceção síncrona
        if(mcause == 2){
            //instrução ilegal
            printf("<trap.c - mtrap> [CPU#:%d]:" "Instrução ilegal. Endereço: %p\n", tf->hartid, tf->epc);
            tf-> epc = tf -> epc + 4; //pula a instrução que causou a exceção

        } else if(mcause == 9){
            //chamada de sistema do superisor(Modo-S)
            printf("<trap.c> Chamada de sistema -- \n");

            if(tf->a7 == 1){
                //oola
                printf("A primeira chamada de sistema...\n");

            } else if (tf->a7 == 2){
                //write("string",size);
                printf("A segunda chamada de sistema...\n");
                char *str = (char*) tf->a0;
                for(int i=0; i < tf->a1; i++){
                    uart_putc(str[i]);
                }
            tf-> epc = tf -> epc + 4; //pula a instrução que causou a exceção

            } else {
                //nenhuma das exceções tratadas anteriormente
                panic("Exceção não tratada");
            }
        
        } else {

            //interrupçoes (exceções assíncronas)
            cause = mcause & 0xfff;
            switch(cause){
                case 7:
                    printf("\n \u23F0 Interrupção do temporizador modo-M\n");
                    *mtimecmp = *(uint64*) CLINT_MTIME + 10000000;
                    break;
                default:
                    panic("Uma interrupção não tratada :-( \n");
                    break;
            }

            printf("Uma interrupção\n");
            
        }
    }
}