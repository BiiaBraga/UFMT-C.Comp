import java.util.Scanner;

public class Ex4_29 {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        System.out.print("Digite o tamanho do lado do quadrado (entre 1 e 20): ");
        int tamanho = input.nextInt();

        while (tamanho < 1 || tamanho > 20) {
            System.out.print("Tamanho inválido. Digite um tamanho entre 1 e 20: ");
            tamanho = input.nextInt();
        }

        for (int i = 1; i <= tamanho; i++) {
            for (int j = 1; j <= tamanho; j++) {
                if (i == 1 || i == tamanho || j == 1 || j == tamanho) {
                    System.out.print("* ");
                } else {
                    System.out.print("  ");
                }
            }
            System.out.println();
        }
    }
}
