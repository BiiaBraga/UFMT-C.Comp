#include <stdarg.h>

//---------prototipação-----------//
int perimetro(int lados, ...);

//---------implementação---------//
int perimetro(int lados, ...){
    
    int per = 0; 
    va_list ap; //ponteiro para os argumentos de perimetro
    va_start(ap, lados); //inicializa ao para percorrer os argumentos

    for(int i = 0; i < lados; i++){
        per += va_arg(ap, int); //pega o próximo argumento
    }
    
    return per;
}