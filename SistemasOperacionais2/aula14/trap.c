#include "defs.h"
#include "proc.h"
#include "riscv.h"
#include "memlayout.h"

void mtrap(uint64 mtval, uint64 mcause, trap_frame_t *tf)
{
    uint16 cause;
    uint64 *mtimecmp = (uint64 *)CLINT_MTIMECMP(0);
    uint64 *mtime = (uint64 *)CLINT_MTIME;
    if ((long)mcause > 0)
    {
        // excessao sincrona
        if (mcause == 2)
        {
            printf("<trap.c - mtrap>: [CPU#:%d]:"
                   "Instrução ilegal. Endereco %p\n",
                   tf->hartid, tf->epc);
            tf->epc = tf->epc + 4; // pula a instrução que causou a execao
        }
        else if (mcause == 9)
        {
            printf("<trap.c> Chamada de sistema -- \n");
            if (tf->a7 == 1)
            {
                printf("A primeira chamada de sistema...\n");
            }
            else if (tf->a7 == 2)
            {
                char *str = (char *)tf->a0;
                for (int i = 0; i < tf->a1; i++)
                {
                    uart_putc(str[i]);
                }
                tf->epc = tf->epc + 4;
            }
            else if (tf->a7 == 3){
                printf("A terceira chamada de sistema...\n");
                int segundos = tf -> a0;
                int start_time = *mtime;
                int end_time = start_time + segundos * 10000000;
                while(*mtime < end_time);
                tf->a0 = (end_time - start_time)/10000000;
                
            }

            else
            {
                // nenhuma das exeções tratadas anteriormente
                panic("Exececao nao tratada");
            }
        }

        else
        {
            cause = mcause & 0xfff;
            switch (cause)
            {
            case 7:
                printf("\n \u23F0 Interrupção do temporizador modo-M\n");
                *mtimecmp = *(uint64 *)CLINT_MTIME + 10000000;
                break;
            default:
                panic("Uma interrupção nao tratada:-(\n");
                break;
            }
        }
    }
}