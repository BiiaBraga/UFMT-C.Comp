package Ex3_11;

import java.util.Scanner;

public class AccountTest {

    //metodo main
    public static void main(String[] args){

        //cria um objeto Scanner
        Scanner input = new Scanner(System.in);

        //cria um objeto Account
        Account account1 = new Account("Beatriz Braga Silva", 50.00);
        Account account2 = new Account("Lucas Silva Cardoso dos Santos", 7.25);

        // exibe saldo inicial de cada objeto
        System.out.printf("%s balance: $%.2f %n",account1.getName(),account1.getBalance()); 
        System.out.printf("%s balance: $%.2f %n%n",account2.getName(),account2.getBalance());
        
        //deposita na conta 1
        System.out.print("Digite o valor a deposita na conta 1: "); 
        double depositAmount = input.nextDouble(); // obtém a entrada do usuário
        System.out.printf("%nAdicionando %.2f na conta 1%n%n", depositAmount);
        account1.deposit(depositAmount); // adiciona o saldo de account1

        // exibe os saldos
        System.out.printf("conta do(a) %s: $%.2f %n",account1.getName(),account1.getBalance()); 
        System.out.printf("conta do(a) %s: $%.2f %n%n",account2.getName(),account2.getBalance());

        //deposita na conta 2
        System.out.print("Digite o valor a deposita na conta 2: "); 
        depositAmount = input.nextDouble(); // obtém a entrada do usuário
        System.out.printf("%nAdicionando %.2f na conta 2%n%n", depositAmount);
        account2.deposit(depositAmount); // adiciona o saldo de account1

        // exibe os saldos novamente
        System.out.printf("conta do(a) %s: $%.2f %n",account1.getName(),account1.getBalance()); 
        System.out.printf("conta do(a) %s: $%.2f %n%n",account2.getName(),account2.getBalance());

        //saca da conta 1
        System.out.print("Digite o valor a sacar da conta 1: "); 
        double withdrawAmount = input.nextDouble(); // obtém a entrada do usuário
        account1.withdraw(withdrawAmount); // adiciona o saldo de account1

        // exibe os saldos
        System.out.printf("conta do(a) %s: $%.2f %n",account1.getName(),account1.getBalance()); 
        System.out.printf("conta do(a) %s: $%.2f %n%n",account2.getName(),account2.getBalance());

        //saca da conta 2
        System.out.print("Digite o valor a sacar da conta 2: "); 
        withdrawAmount = input.nextDouble(); // obtém a entrada do usuário
        account2.withdraw(withdrawAmount); // adiciona o saldo de account2

        // exibe os saldos
        System.out.printf("conta do(a) %s: $%.2f %n",account1.getName(),account1.getBalance()); 
        System.out.printf("conta do(a) %s: $%.2f %n%n",account2.getName(),account2.getBalance());

    }
}
