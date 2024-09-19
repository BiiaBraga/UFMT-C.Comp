package Ex4_20;
import java.util.Scanner;

public class SalarioTest {


    //metodo main
    public static void main(String[] args){

        //criar Scanner
        Scanner input = new Scanner(System.in);
        
        //ler valor do usuario
        System.out.println("Insira o nome do funcionario: ");
        String nome = input.nextLine();
        System.out.println("Insira o numero de horas trabalhada por esse funcionario semana passada: ");
        int horas = input.nextInt();
        System.out.println("Insira o salario-hora deste funcionario: ");
        int sal = input.nextInt();
        System.out.printf("%n%n");

        //cria um objeto pessoa1
        Salario funcionario1 = new Salario (nome, horas, sal);

        System.out.println("-----------------------------------------------------------------------");
        
        //-----------------------------------------------------------------------------------------------------------------
        Scanner input2 = new Scanner(System.in);
        //ler valor do usuario
        System.out.println("Insira o nome do funcionario: ");
        nome = input2.nextLine();
        System.out.println("Insira o numero de horas trabalhada por esse funcionario semana passada: ");
        horas = input2.nextInt();
        System.out.println("Insira o salario-hora deste funcionario: ");
        sal = input2.nextInt();
        System.out.printf("%n%n");

        //cria um objeto pessoa1
        Salario funcionario2 = new Salario (nome, horas, sal);

        System.out.println("-----------------------------------------------------------------------");

        //-----------------------------------------------------------------------------------------------------------------
        Scanner input3 = new Scanner(System.in);
        //ler valor do usuario
        System.out.println("Insira o nome do funcionario: ");
        nome = input3.nextLine();
        System.out.println("Insira o numero de horas trabalhada por esse funcionario semana passada: ");
        horas = input3.nextInt();
        System.out.println("Insira o salario-hora deste funcionario: ");
        sal = input3.nextInt();
        System.out.printf("%n%n");

        //cria um objeto pessoa1
        Salario funcionario3 = new Salario (nome, horas, sal);

        System.out.println("-----------------------------------------------------------------------");

        //imprime as informações do funcionario1
        
        funcionario1.imprime(funcionario1);
        funcionario2.imprime(funcionario2);
        funcionario3.imprime(funcionario3);
    }

    
}
