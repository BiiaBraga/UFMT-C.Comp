// Compara inteiros utilizando instruções if, operadores relacionais e operadores de igualdade.

import java.util.Scanner; // programa utiliza a classe Scanner

//classe Comparacao
public class Comparacao {

    public static void main(String[] args) {

        // cria um Scanner para obter entrada
        Scanner input = new Scanner (System.in);

        //variaiveis
        int number1;
        int number2;

        //entradas e saidas
        System.out.print("Digite o primeiro numero: ");
        number1 = input.nextInt();

        System.out.print("Digite o segundo numero: ");
        number2 = input.nextInt();

        //comparações
        if (number1 == number2){
            System.out.printf("%d eh igual a %d%n", number1, number2);
        }

        if (number1 != number2){
            System.out.printf("%d eh diferente de %d%n", number1, number2);
        }

        if (number1 > number2){
            System.out.printf("%d eh maior que %d%n", number1, number2);
        }

        if (number1 < number2){
            System.out.printf("%d eh menor que %d%n", number1, number2);
        }
        
        if (number1 >= number2){
            System.out.printf("%d eh maior ou igual a %d%n", number1, number2);
        }

        if (number1 <= number2){
            System.out.printf("%d eh menor ou igual a %d%n", number1, number2);
        }

    } //fim do metodo main
} //fim da classe Comparacao
