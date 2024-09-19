// código para tratamento de exceções

#include "proc.h"
#include "riscv.h"
#include "defs.h"
#include "memlayout.h"

void
mtrap(uint64 mtval, uint64 mcause, trap_frame_t *tf){
    uint16 cause;
    uint64 *mtimecmp = (uint64*) CLINT_MTIMECMP(0);
    uint64 *mtime = (uint64*)CLINT_MTIME;
    uint32 irq;

    if ( (long) mcause > 0) {
        // Exceção síncrona
        if(mcause == 2) { 
            //Instrução ilegal
            printf("<trap.c - mtrap> [CPU#:%d]:" 
                "Instrução ilegal. Endereço: %p\n",
                tf->hartid, tf->epc
            );
            tf->epc = tf->epc + 4; // pula a instrução que causou a exceção
        }
        else if (mcause == 9) {
            // Chamada de sistema do supervisor (Modo-S)
            printf("<trap.c>  Chamada de sistema -- \n");
            if (tf->a7 == 1) {
                printf(" A primeira chamada de sistema ... \n");
            }
            else if(tf->a7 == 2) {
                // write("string", size)
                char *str = (char *) tf->a0;
                for(int i = 0; i < tf->a1; i++) {
                    uart_putc(str[i]);
                }
            }   else if (tf->a7 == 3){
                printf("A terceira chamada de sistema...\n");
                int segundos = tf -> a0;
                int start_time = *mtime;
                int end_time = start_time + segundos * 10000000;
                while(*mtime < end_time);
                tf->a0 = end_time - start_time/10000000;
        }
            else {
                printf(" Chamada de sistema desconhecida ... \n");
            }
            tf->epc = tf->epc + 4;
        }
        else {
            // Nenhuma das exceções tratadas anteriormente
            panic("Exceção não tratada");
        }
    }
    else {
        // interrupções (exceções assíncronas)
        cause = mcause & 0xfff;
        switch(cause) {
            case 7:
                //printf("\n \u23F0 Interrupção do temporizador modo-M\n");
                //Nova interrupção de 1 segundo
                *mtimecmp = *(uint64*)CLINT_MTIME + 10000000; 
                break;
            case 11:
                //interrupção externa
                //obtem o IRQ que causou a inetrrupção
                irq = plic_claim();
                switch(irq){
                    case UART_IRQ:
                        //teclado
                        //printf("\n Interrupção do teclado\n");
                        console_handler();
                        break;
                    default:
                        printf("Interrupção externa não tratada");
                        break;
                }
                //interrupção atendida
                plic_complete(UART_IRQ);
                break;
            default:
                panic("Uma interrupção não tratada :-(\n");
                break;
        }
        
    }
}