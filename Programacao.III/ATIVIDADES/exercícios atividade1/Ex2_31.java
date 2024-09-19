//EXERCICIO 2.31 do livro JAVA

//Classe
public class Ex2_31 {

    public static void main (String[] args){

        //declaração de variaveis
        int num1, num2, num3;

        //saida
        System.out.println ("number  square  cube");

        //laço para calcular e imprimir
        for(int i = 0; i <=10; i++){

            num1 = i;
            num2 = i * i;
            num3 = i * i * i;

            System.out.printf ("%-8d%-8d%-8d\n", num1, num2, num3); //-8 alinha

        } //fim do for
    } //fim do metodo main
} //fim da classe
