#include "types.h"
#include "defs.h"

void console_handler(){
    int c;

    c = uart_getc(); // Lê caracter do teclado

    if ( c == -1) // Nada de novo para ler
        return;
    switch(c) {
        case '\r': // Enter
            uart_putc('\r');
            uart_putc('\n');
            break;
        case 127: //Delete
            uart_putc('\b');//move cursor uma posição para esquerda
            uart_putc(' '); //apaga caracter e move cursor p/ direita
            uart_putc('\b'); // volta cursor para posição original
            break;
        default:
            uart_putc(c);    
    }    

}