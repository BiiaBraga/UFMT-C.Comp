#include "memlayout.h"
#include "defs.h"
#include "console.h"
#include "types.h"
#include "riscv.h"


// Rótulo definido em trap_handler.s
// Código para salvamento de contexto
extern void mvector(void);


void puts(char *s) {
    while (*s != 0) {
        uart_putc(*s++);
        /* O mesmo que:
          putc(*s);
          s++;
         */
    }
}


int main() {
    // Execeuta o main no modo supervisor ! 
    // uart_init();
    // limpar tela e move cursor para posição (0,0);
    puts(CLEAR_SCREEN CURSOR_UP_LEFT); 

    //Inicialização das páginas do heap
    // memory_init();

    puts(BOLD GREEN);
    puts("\u26f0 RoS - Roncador Operating System\n" RESET_BOLD);
    
    // int per = perimetro(3, 3, 4, 5);  //perímetro de um triângulo
    
    // printf("O perimetro do triângulo é %d (%x)\n", per, per);

    // printlng(per, 2);
    // puts("\n");
    
    // if(per == 12)
    //     puts("Cálculo do perímetro está OK\n");
    // else 
    //     puts("Cálculo do perímetro está ERRADO\n");
    
    // per = perimetro(4, 5, 5, 5, 5);  //perímetro de um quadrado
    
    // if(per == 20)
    //     puts("Cálculo do perímetro está OK\n");
    // else 
    //     puts("Cálculo do perímetro está ERRADO\n");
    
    // printf("Ponteiro inventado: %p | endereço da variável c: %p\n", 
    // (uint64 *) 0x12345678, &c);

    // printf("Oi %%.\n");

    // printf("String:%s\n", "Um teste ...");

    puts(RESET_COLOR);
    printf("Dormindo por 2 segundos...\n");
    sleep(2);
    printf("Acordei\n");
    write("Que saiba morrer o que viver não soube\n", 12);
    for(;;);

}

// Ponto de entrada do kernel depois do boot
// Executa  no modo M
void entry() {
    memory_init();

    // CSR mtvec <- "mvector"
    // Quando ocorrer uma exceção a máquina pula para o 
    // endereço de "mvector"
    w_mtvec((uint64)mvector);

    // Estamos no modo máquina (M), o mais privilegiado
    // Muda para o modo supervisor (U), um modo menos privilegiado
    uint64 x = r_mstatus();
    //Zeramos o campo MPP
    x = x & ~MSTATUS_MPP_MASK;
    //Setamos o campo MPP para MSTATUS_MPP_S (01)
    x = x | MSTATUS_MPP_S;
    w_mstatus(x);
    //Seta mepc para apontar para main()
    w_mepc((uint64)main);

    /* 
        Habilita interrupções
        mstatus.MPIE <- 1
    */

    x = x | (1 << 7);  // campo MPIE  em 1
    w_mstatus(x);

    // Habilita interrupções do temporizador e externas
    x = r_mie();
    x = x | (1 << 7);  //Habilita temporizador
    x = x | (1 << 11); // habilita interrrupções externas
    w_mie(x);

    /* Configurar o temporizador
      - Queremos ser interrompidos em 1 segundo
      - 1 segundo = 10.000.000 = 10MHz
      - Quando mtime > mtimecmp temos uma interrupção do temporizador
    */

    uint64 *mtimecmp =  (uint64 *) CLINT_MTIMECMP(0); // processador #0
    uint64 *mtime = (uint64 *) CLINT_MTIME;
    *mtimecmp = *mtime + 10000000;

    //
    uart_init();
    printf("UART inicializado\n");
    plic_init();
    printf("PLIC inicializado\n");


    asm volatile("mret"); // Salta para o endereço armazenado em `mepc`
}

