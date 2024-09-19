#include "defs.h"
#include "types.h"
#include <stdarg.h>

static char *digits = "0123456789abcdef";

void
printlng(long int val, int base) {
    long l;
    char s[66];
    int i = 0;

    if (val < 0) {
        l = -val;
    }
    else {
        l = val;
    }
    if (l == 0) {
        s[i++] = '0';
    }
    while(l) { 
        int d = l % base;
        s[i++] = digits[d];
        l = l / base;
    }
    if( base == 16){
        s[i++] = 'x';
        s[i++] = '0';
    }
    if (base == 2) {
        s[i++] = 'b';
        s[i++] = '0';
    }

    if (val < 0) {
        s[i++] = '-';
    }
    // imprimir string ao contrário
    while(i > 0) {
        uart_putc(s[--i]);
    }
}

void
printptr(void *ptr) {
    uint64 addr = (uint64) ptr;
    char s[66];
    int i = 0;
    while(addr) { 
        s[i++] = digits[addr % 16];
        addr = addr / 16;
    }
    s[i++] = 'x';
    s[i++] = '0';
    while(i > 0) {
        uart_putc(s[--i]);
    }
}

// a função aceita um ou mais argumentos
void printf(char *s, ...) {
    va_list ap; // apontador para a lista de argumentos
    int c; 
    char *str;
    va_start(ap, s); // inicializa ap com o primeiro argumento    
    for(; (c = *s) != 0; s++) {
        if (c != '%') {
            uart_putc(c);
        }
        else {
            c = *(++s);
            switch(c) {
                case '%':
                    uart_putc(c);
                    break;
                case 'd':
                    printlng(va_arg(ap, int), 10);
                    break;
                case 'x':
                    printlng(va_arg(ap, int), 16);
                    break;
                case 'l':
                    printlng(va_arg(ap, long), 10);
                    break;
                case 'p':
                    printptr(va_arg(ap, void *));
                    break;
                case 's':
                    str = va_arg(ap, char *);
                    while (*str != 0) {
                        uart_putc(*str++);
                    }      
                    break;    
            }
        }
    }
}


//panic! - função para tratar erros fatais
void panic(char *s) {
    printf("\u2671 Panic - %s\n", s);
    for(;;); // loop infinito
}
