package Ex3_16;
import java.util.Scanner;

public class HeartRatesTest {

    //metodo main
    public static void main(String[] args){
    
        //cria um objeto Scanner
        Scanner input = new Scanner(System.in);

        //Le as informações do usuario
        System.out.println("Insira seu nome e sobrenome: ");
        String nome = input.nextLine(); 
        String sobrenome = input.nextLine();
        System.out.printf("%nInsira o dia, mes e ano do sue nascimento: %n");
        int dia = input.nextInt(); 
        int mes = input.nextInt(); 
        int ano = input.nextInt();

        //cria um objeto pessoa1
        HeartRates pessoa1 = new HeartRates (nome, sobrenome, dia, mes, ano );

        //imprime as informações da pessoa
        System.out.printf("%nnome: %s %s%n", pessoa1.getNome(), pessoa1.getSobrenome());
        System.out.printf("Data de nascimento: %d/%d/%d%n", pessoa1.getDia(), pessoa1.getMes(), pessoa1.getAno());
        System.out.printf("Idade: %d%n", pessoa1.idade(pessoa1.getAno()));
        System.out.printf("Frequência Máxima: %d%n", pessoa1.FreqMax(pessoa1.idade(pessoa1.getAno())));
        System.out.printf("Frequência Alvo está entre %.2f e %.2f%n", 
        pessoa1.AlvoBaixo(pessoa1.FreqMax(pessoa1.idade(pessoa1.getAno()))), pessoa1.AlvoAlto(pessoa1.FreqMax(pessoa1.idade(pessoa1.getAno()))));

    }
}
