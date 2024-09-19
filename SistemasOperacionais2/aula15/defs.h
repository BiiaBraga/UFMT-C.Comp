#include "types.h"

// UART
int uart_getc();
void uart_putc(char c);
void uart_init();

//PLIC
void plic_init();
uint32 plic_claim();
void plic_complete(uint32 irq);

// printf
void printlng(long int val, int base);
void printptr(void *ptr);
void printf(char *s, ...);
void panic(char *s);

//variadics - teste
int perimetro(int lados, ...);

//Memória
void memory_init();

//chamadas de sistema
void ola();
void write(char *str, int nbytes);
int sleep(int segundos);

void console_handler();