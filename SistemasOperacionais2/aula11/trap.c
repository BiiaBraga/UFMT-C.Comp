//código para tratamento de exceções
#include "proc.h"
#include "riscv.h"


void 
mtrap(uint64 tval, uint64 cause, trap_frame_t *tf){

    // tf-->epc = tf-->epc + 4
}