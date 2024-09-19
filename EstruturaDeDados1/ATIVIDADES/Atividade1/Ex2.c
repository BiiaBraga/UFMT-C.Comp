#include <stdio.h>

int main(){

    //declarando variaveis
    float raio;
    double area;

    //entrada do usuario
    scanf("%f", &raio);

    //realiza a conta
    area = (raio * raio) * 3.14159;

    //imprime
    printf("A=%.4f\n", area);

}