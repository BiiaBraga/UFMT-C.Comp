#include "types.h"
#include "defs.h"
#include "memlayout.h"

extern uint64 stack_start[]; // avariavel já foi criada em outro a
extern uint64 stack_end[];
extern char text_end[];

long total_pages; //páginas da pilha
long alloc_start; //inicio da região alocável do heap

#define HEAP_START stack_end
#define HEAP_END (uint8*) (KERNEL_START + MEMORY_LENGTH)
#define TEXT_END (uint8*) text_end
#define HEAP_SIZE ((uint64)HEAP_END - (uint64)HEAP_START)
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
void set_last_page_flag(uint8 *desc, uint8 flag){
    //seta a flag de página livre para 1
    if (flag)
        *desc = *desc | LASTPG;
    else
        *desc = *desc & ~LASTPG;
}

// page_round_up(4095) --> 4096
// page_round_up(5000) --> 8192
// page_round_up(4096) --> 4096
//Retornar o endereço da próxima página que seja multiplo de 4096
uint64 page_round_up(uint64 addr){
    if(addr % PAGE_SIZE == 0){
        return addr; //já é multiplo de 4096
    }

    return addr - (addr % PAGE_SIZE) + PAGE_SIZE;
}

//page_round_down(4096) --> 0
//Arredondar para baixo o endereço da página
uint64 page_round_down(uint64 addr){
    return addr - (addr % PAGE_SIZE);
}

//Cria e inicializar os descritores de página
void pages_init(){
    uint8 *desc = (uint8 *) HEAP_START;
    int reserved_pages;
    total_pages = HEAP_SIZE / PAGE_SIZE;
    reserved_pages = total_pages / PAGE_SIZE;

    if(total_pages % PAGE_SIZE){
        reserved_pages++;
    }

    //paginas que podem ser alocadas
    total_pages -= reserved_pages;

    for(int i = 0; i < total_pages; i++){
        desc[i] = FREEPG;
    }

    printf("Páginas reservadas aos descritores: %d\n", reserved_pages);
    printf("Páginas alocáveis (e livres): %d\n", total_pages);

    alloc_start = page_round_up((uint64) HEAP_START * reserved_pages *PAGE_SIZE);
}

//
void memory_init(){
    printf("\n\nIniciando memória...\n");
    pages_init();
    printf("Descritores de páginas inicializados\n");
    printf("Layout da memória do kernel\n\n");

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
    printf("\t fim: %p\n\n\n", HEAP_END );
}

//aloca páginas de memória
void *kalloc(int pages){
    uint8 *ptr;
    uint8 *fp_desc = 0; //descritor de pagina livre
    int count = 0;

    if(pages <= 0) return 0;
    for(int i = 0; i < total_pages; i++){
        ptr = (uint8 *) HEAP_START + i; 
        if(free_page(*ptr)){
            if(count == 0) fp_desc = ptr;
            count++;
        } else {
            //recomeça a busca
            count = 0;
            fp_desc = 0;
        }
        if (count == pages){
            //encontrou páginas suficientes. Interromper a busca
            break;
        }
    }
    if(count < pages) return 0; //não encontrou páginas suficientes
    for(int i = 0; i < pages; i++){
        set_free_page_flag(fp_desc + i, !FREEPG);
        set_last_page_flag(fp_desc + i, !LASTPG);
    }
    //Marcar a última página do bloco alocado
    set_last_page_flag(fp_desc + pages - 1, LASTPG);
    int desc_pos = (uint64) fp_desc - (uint64) HEAP_START;
    return (void*) (alloc_start + desc_pos * PAGE_SIZE);
}