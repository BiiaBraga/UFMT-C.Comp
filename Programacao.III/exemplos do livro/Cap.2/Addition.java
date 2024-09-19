// Programa de adição que insere dois números, então exibe a soma deles.

import java.util.Scanner; // programa utiliza a classe Scanner

// Classe addition 
public class Addition {

    // método main 
    public static void main(String[] args) {
        
        // cria um Scanner para obter entrada
        Scanner entrada = new Scanner(System.in); 
        
        //variaiveis
        int number1;  
        int number2; 
        int sum; 

        //entradas e saidas
        System.out.print("Digite o primeiro numero: "); // saida
        number1 = entrada.nextInt(); // lê primeiro o número fornecido pelo usuário 

        System.out.print("Digite o segundo numero: "); // saida
        number2 = entrada.nextInt(); // lê o segundo número fornecido pelo usuário 

        sum = number1 + number2; // soma os números

        System.out.printf("A soma eh %d%n", sum); // exibe a soma 
        
    } // fim do método main
} // fim da classe Addition