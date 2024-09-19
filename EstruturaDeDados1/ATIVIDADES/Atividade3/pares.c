//PARES

//bibliotecas
#include <stdio.h>

//função principal
int main() {

int valor;

//Le
scanf ("%d", &valor);
scanf ("%d\n", pares(valor));

}

//função
int pares (int i) {
    if (i == 1)
        return 0;
    else if (i % 2 == 0)
        printf ("%d\n", i);
    return pares (i - 1);
}