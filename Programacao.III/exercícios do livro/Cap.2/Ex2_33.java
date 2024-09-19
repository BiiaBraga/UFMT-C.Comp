//EXERCICIO 2.33 do livro JAVA

import java.util.Scanner;

//Classe
public class Ex2_33 {

    //metodo main
    public static void main(String[] args){

        Scanner input = new Scanner (System.in);

        //declarando variaveis
        float peso, altura, IMC;

        //entrada e saida
        System.out.println("Insira o seu peso: ");
        peso = input.nextFloat();

        System.out.println("Insira a sua altura: ");
        altura = input.nextFloat();

        //Calcula o IMC

        IMC = peso / (altura * altura);

        System.out.printf("%nO seu IMC eh %f%n%nVALORES DO IMC%nAbaixo do peso: menor que 18.5%nNormal: entre 18.5 e 24.9%nSobrepeso: entre 25 e 29.9%nObeso: 30 ou maior", IMC);


    }
    
}
