//EXERCICIO 2.31 do livro JAVA

import java.util.Scanner;

//Classe
public class Ex2_34 {

    //metodo main
    public static void main(String[] args){

        //declarando
        float taxa = 0.011F;
        long populacao = 8017000000L;
        float next;
        

        //saida
        System.out.println("A população mundial atual eh de 8.0 bilhoes!");
        System.out.println("A taxa de crescimento demografico mundial anual eh de 1.1%\n" );

        //laço que calcula a população estimada e imprime
        for (int ano = 1; ano <= 5; ano++){

            next = (populacao * taxa ) + populacao; 

            //imprime
            System.out.printf("A populacao estimada para o ano %d eh %f!%n", ano, next);

            //
            taxa = taxa + 0.01F;

        }
    }   
}
