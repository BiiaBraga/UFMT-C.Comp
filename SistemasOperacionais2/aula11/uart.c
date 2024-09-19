#include"memlayout.h"
#include "types.h"

#define RBR 0
#define THR 0
#define IER 1
#define FCR 2
#define LCR 3
#define LSR 5

char 
read_reg(uint8 reg){
    char c;
    volatile char * base = (char *)UART;
    c = *(base + reg);
    return c;
}

void
write_reg(uint8 reg, char c) {
    volatile char * base = (char *)UART;
    *(base + reg) = c;
}

void 
uart_init(){
    write_reg(FCR, 1);
    //dados de 8 bits
    write_reg(LCR, 3);
    //habulita interupções
    write_reg(IER, 1);
}

int
uart_getc(){
    char c;
    if((read_reg(LSR)&& 1)== 0){
        return -1;
    }
    c = read_reg(RBR);
    return c;
}
//imprime caracter
void uart_putc(char c){
    while((read_reg(LSR) & (1 << 5))==0)
    ;
    write_reg(THR, c);
}




