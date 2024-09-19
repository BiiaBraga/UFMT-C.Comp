#include "types.h"
#include "defs.h"
#include "memlayout.h"

extern uint64 *stack_start; // avariavel já foi criada em outro a
extern uint64 *stack_end;

extern char text_end[];
long total_pages; //páginas da pilha
long alloc_start; //inicio da região alocável do heap

#define HEAP_START stack_end
#define HEAP_END (uint8*) (KERNEL_START + MEMORY_LENGTH)
#define TEXT_END (uint8*) text_end
#define HEAP_SIZE (uint64)HEAP_END - (uint64)HEAP_START
#define FREEPG 0x1 //página livre
#define LASTPG 0x2 //Ultima página do bloco alocado?

//verifica se a página está livre
int free_page(uint8 desc){
    if(desc & FREEPG) return 1;
    return 0;
}

//é a ultima página do bloco locado?
int last_page(uint8 desc){
    if (desc & LASTPG) return 1;
    return 0;
}

//
void set_free_page_flag(uint8 *desc, uint8 flag){
    //seta a flag de página livre para 1
    if (flag)
        *desc = *desc | FREEPG;
    else
        *desc = *desc & ~FREEPG;
}

//
void set_free_page_flag(uint8 *desc, uint8 flag){
    //seta a flag de página livre para 1
    if (flag)
        *desc = *desc | LASTPG;
    else
        *desc = *desc & ~LASTPG;
}
