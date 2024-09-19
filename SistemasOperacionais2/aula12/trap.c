//código para tratamento de exceções
#include "proc.h"
#include "riscv.h"
#include "defs.h"


void 
mtrap(uint64 tval, uint64 cause, trap_frame_t *tf){

    printf("<trap.c>: Houve uma exceção... \n");
    tf-> epc = tf -> epc + 4; //pula a instrução que causou a exceção
}