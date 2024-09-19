#include <stdio.h>

int main(){

    //declarando variaveis
    double A,B,C;
    double delta, R1, R2;

    //le o numero do usuario
    scanf("%lf %lf %lf",&A, &B, &C);

    //realiza conta
    delta = ((B*B) - (4*A*C));

    R1 = (-B + sqrt(delta)) / (2 * A);
    R2 = (-B - sqrt(delta)) / (2 * A);

    //If e else para ver oq eh calculavel
    if (delta<0 || A==0){
        printf("Impossivel calcular\n");
    } else {
        printf("R1 = %.5lf\n", R1);
        printf("R2 = %.5lf\n", R2); 
    }
}