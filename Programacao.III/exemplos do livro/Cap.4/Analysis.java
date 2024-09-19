//bibliotecas
import java.util.Scanner;

public class Analysis {
    
    public static void main(String[] args){

        //variaveis
        int cont = 0;
        int result;
        int aprovado = 0;
        int reprovado = 0;

        //cria Scanner
        Scanner input = new Scanner(System.in);

        //informa ao usuario oq significa 1 e 2
        System.out.println("1 = aprovado e 2 = reprovado");

        while (cont < 10){
            System.out.println("Insira resultado:");
            result = input.nextInt();

            if(result == 1){
                aprovado++;
            } else {
                reprovado++;
            }

            cont++;

        }

        //imprime a qtd de aprovados e reprovados
        System.out.printf("Aprovados: %d%n", aprovado);
        System.out.printf("Reprovados: %d%n", reprovado);

        //verifica se o instrutor ganha bonus
        if (aprovado > 8){
            System.out.println("Bonus to instructor!");
        }
    }
}
