#include "memlayout.h"
#include "defs.h"
#include "console.h"
#include "types.h"

//static void putc(char c){
//    volatile char *reg = (char *) UART;
//    *reg = c;
//}

void puts(char *s){
    while(*s != 0){
        uart_putc(*s++);
        /*  O mesmo que:
            putc(*s);
            s++;
        */
    }
}

void ProgressBar(int progress){

    switch(progress){

        case(1):
            puts(BOLD RED_BACK);
            puts("  ");
            puts(RESET_COLOR " 10%");
            break;
        case(2):
            uart_putc('\b'); //move cursor uma posição para a esquerda
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD RED_BACK);
            puts("  ");
            puts(RESET_COLOR " 20%");
            
            break;
        case(3):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD PINK_BACK);
            puts("  ");
            puts(RESET_COLOR " 30%");
            break;
        case(4):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD PINK_BACK);
            puts("  ");
            puts(RESET_COLOR " 40%");
            break;
        case(5):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD PURPLE_BACK);
            puts("  ");
            puts(RESET_COLOR " 50%");
            break;
        case(6):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD PURPLE_BACK);
            puts("  ");  
            puts(RESET_COLOR " 60%");
            break;  
        case(7):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD BLUE_BACK);
            puts("  ");
            puts(RESET_COLOR " 70%");
            break;
        case(8):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD BLUE_BACK);
            puts("  ");
            puts(RESET_COLOR " 80%");
            break;
        case(9):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD CIANO_BACK);
            puts("  "); 
            puts(RESET_COLOR " 90%");   
            break;
        case(10):
            uart_putc('\b'); 
            uart_putc('\b');
            uart_putc('\b');
            uart_putc('\b');
            puts(BOLD CIANO_BACK);
            puts("  ");
            puts(RESET_COLOR " 100% --> Progress complete\n\n"); 
            puts("          ┌─┐   ─┐                                       \n");
            puts("          │▒│ /▒/                                         \n");
            puts("          │▒│/▒/                                          \n");
            puts("          │▒ /▒/─┬─┐                FIM.                  \n");
            puts("          │▒│▒|▒│▒│                                       \n");
            puts("          ┌┴─┴─┐-┘─┘                                      \n");
            puts("          │▒┌──┘▒▒▒│                                      \n");
            puts("          └┐▒▒▒▒▒▒┌┘                                      \n");
            puts("          └┐▒▒▒▒┌┘                                        \n");
            puts("\n\n");           
            break;

    }

}

void entry(){
    
    int c;
    int i = 0;

    uart_init();

    //limpar tela e mover cursor para posição 0;0
    puts(CLEAR_SCREEN CURSOR_UP_LEFT); 
    
    memory_init();
    
    puts(BOLD PURPLE_BACK WHITE);

    //INTRODUÇÃO------------------------------------------------------------------
    puts("\n\n");
    puts("                                                              \n");
    puts("          P  /_\\  P                                           \n");
    puts("         /_\\_|_|_/_\\                                          \n");
    puts("     n_n | ||. .|| | n_n               Bem vindo ao           \n");
    puts("     |_|_|nnnn nnnn|_|_|      MeowOS - Meow Operating System  \n");
    puts("    |" "  |  |_|  |"  " |                                            \n");
    puts("    |_____| ' _ ' |_____|                                     \n");
    puts("          \\__|_|__/                                           \n");
    puts("                                                              \n");
    puts("\n\n");
    puts(RESET_COLOR);

    //PRINTF
    puts(BOLD GREEN_BACK BLUE);
    puts("Teste com a função printlng: ");
    printlng(63,10);
    puts("                               \n\n");

    //PERIMETRO---------------------------------------------------------------------
    puts(BOLD PINK_BACK BLUE);
    printf("PERIMETRO DO TRIANGULO                                        \n");
    
    int per = perimetro(3,3,4,5); //perimetro de um triangulo
    printlng(per,10);
    puts("                                                            \n");
    printlng(per,16);
    puts("                                                            \n");
    printlng(per,2);
    puts("                                                        \n");

    if(per == 12){
        puts("calculo do perimetro esta OK                                  \n\n");
    } else {
        puts("Calculo do perimetro esta ERRADO                              \n\n");
    }

    printf("PERIMETRO DO QUADRADO                                         \n");
    
    per = perimetro(4,5,5,5,5); //perimetro de um quadrado
    if(per == 20){
        puts("calculo do perimetro esta OK                                  \n\n");
    } else {
        puts("Calculo do perimetro esta ERRADO                              \n\n");
        
    }

    //PRINTPTR E PRINTF-------------------------------------------------------------
    
    puts(BOLD PURPLE_BACK WHITE);
    printptr((uint64 *) 0x12345678);
    puts("\n");	
    printptr(&c);
    puts("\n\n");

    printf("Ponteiro inventado: %p | endereco da var. c: %p\n", (uint64 *) 0x12345678, &c);

    int a = 2;
    
    printf("O numero %d em binario eh %b\n", a, a);
    printf("O char eh %c \n", 'b');
    puts(RESET_COLOR"\n\n");


    //BARRA DE PROGRESSO------------------------------------------------------------
    puts(BOLD WHITE_BACK PINK);
    puts("Aperte n para carregar a barra de progresso                   \n\n");
    puts(RESET_COLOR);
    puts("Progress Bar: ");

    
    
    //ESPERANDO CARACTER------------------------------------------------------------
    for(;;){
        c = uart_getc(); //Lê o caracter do teclado
        
        if(c == -1) //Nada de novo para ler
            continue;

        switch(c){

            case '\r': //enter
                uart_putc('\r');
                uart_putc('\n');
                break;

            case 127: 
                uart_putc('\b'); //move cursor uma posição para a esquerda
                uart_putc(' '); //apaga caracter e move cursor para a direita
                uart_putc('\b'); //voltar cursor para posição original
                break;

            case 110:
                if(i <= 10){
                    i++;
                    ProgressBar(i);
                    break;

                } else {
                    puts(RESET_COLOR);
                    puts("n");
                    break;
                }

            //case 'help':
            //    puts("--> aperte n para progredir na barra de progresso\n");
            //    break;
                
            default:
                uart_putc(c);

        }
    }

}