//bibliotecas
#include "types.h"
#include "defs.h"
#include "memlayout.h"
#include "proc.h"
#include "riscv.h"

extern uint64 stack_start[]; // a variável já foi criada em outro arquivo
extern uint64 stack_end[];
extern char text_end[];

long total_pages; // páginas do heap
long alloc_start; // início da região alocável do heap

trap_frame_t trap_frame[4]; //4 trap frames, uma por CPU

#define HEAP_START stack_end
#define HEAP_END (uint8 *) (KERNEL_START + MEMORY_LENGTH)
#define TEXT_END (uint8 *) text_end
#define HEAP_SIZE ((uint64) HEAP_END - (uint64) HEAP_START)
#define FREEPG 0x1 // página livre
#define LASTPG 0x2 // última página do bloco alocado? 

// Verifica se página está livre
int free_page(uint8 desc) {
    if(desc & FREEPG) return 1;
    return 0;
}

// É a última página do bloco alocado?
int last_page(uint8 desc) {
    if(desc & LASTPG) return 1;
    return 0;
}

void set_free_page_flag(uint8 *desc, uint8 flag) {
    // seta a flag de página livre para 1
    if(flag)
        *desc = *desc | FREEPG;
    else
        *desc = *desc & ~FREEPG;
}

void set_last_page_flag(uint8 *desc, uint8 flag) {
    // seta a flag de última página para 1
    if(flag)
        *desc = *desc | LASTPG;
    else
        *desc = *desc & ~LASTPG;
}

// page_round_up(4095) -> 4096
// page_round_up(5000) -> 8192
// page_round_up(4096) -> 4096
// Retornar o endereço da próxima página que seja 
// múltiplo de 4096)
uint64 page_round_up(uint64 addr) {
    if(addr % PAGE_SIZE == 0) return addr; // já é múltiplo de 4096
    return addr - (addr % PAGE_SIZE) + PAGE_SIZE;
}

// page_round_down(4095) -> 0
// Arredondar para baixo o endereço da página
uint64 page_round_down(uint64 addr) {
    return addr - (addr % PAGE_SIZE);
}

//Cria e inicializa os descritores de página
void pages_init(){
    uint8 *desc = (uint8 *) HEAP_START;
    int reserved_pages;
    total_pages = HEAP_SIZE / PAGE_SIZE;
    reserved_pages = total_pages / PAGE_SIZE;
    if(total_pages % PAGE_SIZE) reserved_pages++;
    // páginas que podem ser alocadas
    total_pages -= reserved_pages; 
    for(int i = 0; i < total_pages; i++) {
        desc[i] = FREEPG;
    }
    printf("Páginas reservadas aos descritores:%d\n", reserved_pages);
    printf("Páginas alocáveis (e livres): %d\n", total_pages);
    alloc_start = page_round_up((uint64) HEAP_START + reserved_pages * PAGE_SIZE);
}

// Aloca páginas de memória
void *kalloc(int pages) {
    uint8 * ptr;
    uint8 * fp_desc = 0; // descritor de página livre
    int count = 0;
    if(pages <= 0) return 0;
    for(int i = 0; i < total_pages; i++) {
        ptr = (uint8 *) HEAP_START + i;
        if(free_page(*ptr)) { 
            if(count == 0) fp_desc = ptr;
            count++;
        }
        else {
            //recomeça a busca
            count = 0;
            fp_desc = 0;
        }
        if (count == pages) {
            // encontrou páginas suficientes. Interromper a busca
            break;
        }
    }
    if(count < pages) return 0; // não encontrou páginas suficientes
    // marcar as páginas como alocadas
    for(int i = 0; i < pages; i++) {
        set_free_page_flag(fp_desc + i, !FREEPG);
        set_last_page_flag(fp_desc + i, !LASTPG);
    }
    // marcar a última página do bloco alocado
    set_last_page_flag(fp_desc + pages - 1, LASTPG);
    int desc_pos = (uint64) fp_desc - (uint64) HEAP_START;
    return (void *) (alloc_start + desc_pos * PAGE_SIZE);
}

void strCopy(char *p1, char *p2){
    for (int i = 0; p1[i] != '\0'; i++){
        p2[i] = p1[i];
    }
}

//libera bloco alocado pelo kalloc
void kfree(void *ptr){
    //uint8* desc;
    uint8* desc = (uint8*)HEAP_START+ ((uint64)ptr - alloc_start) /PAGE_SIZE;

    if(ptr == 0){
        return;
    }

    while(!last_page(*desc)){
        set_free_page_flag(desc, FREEPG);
        desc++;
    }

    set_free_page_flag(desc, FREEPG);
    set_last_page_flag(desc, !LASTPG);
}

void memory_init() {
    printf("Iniciando memória...\n");
    pages_init();


    w_mscratch((uint64)&trap_frame[0]);
    //cria pilha para atendimento das exceções
    trap_frame[0].trap_stack = kalloc(1);
    //limpa a pilha
    // memset(trap_frame[0].trap_stack, 0 , PAGE_SIZE);
    trap_frame[0].trap_stack += 4096; //a base da pilha

    printf("Descritores de página inicializados\n");
    printf("Layout da memória do kernel\n");

    printf("Código:\n");
    printf("\t início: %p\n", KERNEL_START);
    printf("\t fim: %p\n", text_end);

    printf("Dados: \n");
    printf("\t início: %p\n", stack_end);
    printf("\t fim: %p\n", HEAP_START);

    printf("Pilha: \n");
    printf("\t início: %p\n", stack_start);
    printf("\t fim: %p\n", stack_end );

    printf("Heap: \n");
    printf("\t início: %p\n", HEAP_START );

    printf("Região alocável do heap começa em:%p\n", (uint8*) alloc_start);
    char *p1 = kalloc(1);
    printf("Uma página alocada. Enderço da página: %p\n", p1);
    char *p2 = kalloc(2);
    printf("Outra página alocada. Enderço da página: %p\n", p2);
    char *p3 = kalloc(1);
    printf("Outra página alocada. Enderço da página: %p\n", p3);

    *p1 = 'O';
    *(p1+1) = 'l';
    p1[2] = 'a';
    p1[3] = '\0'; // terminador de string
    printf("Conteúdo da página 1: %s\n", p1); 

    strCopy(p1, p2);
    printf("Conteúdo da página 2: %s\n", p2);

    kfree(p1);
    printf("Uma página foi desalocada.\n");
    char *p4 = kalloc(1);
    printf("Uma página alocada. Enderço da página: %p\n", p4);
}


