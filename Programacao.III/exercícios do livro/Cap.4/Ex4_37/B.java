package Ex4_37;
import java.util.Scanner;

public class B {
    
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        System.out.print("Digite o número de termos para calcular a estimativa de e: ");
        int n = input.nextInt();

        while (n < 1) {
            System.out.print("Número inválido. Digite um número inteiro maior ou igual a 1: ");
            n = input.nextInt();
        }

        double estimativa = 1.0;
        double fatorial = 1.0;

        for (int i = 1; i < n; i++) {
            fatorial *= i;
            estimativa += 1 / fatorial;
        }

        System.out.println("Estimativa de e com " + n + " termos: " + estimativa);
    }

    
}
