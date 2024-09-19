package Ex4_37;
import java.util.Scanner;

public class A {

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        System.out.print("Digite um número inteiro não negativo: ");
        int n = input.nextInt();

        while (n < 0) {
            System.out.print("Número inválido. Digite um número inteiro não negativo: ");
            n = input.nextInt();
        }

        int fatorial = 1;

        for (int i = n; i > 0; i--) {
            fatorial *= i;
        }

        System.out.println(n + "! = " + fatorial);
    }
}
    

