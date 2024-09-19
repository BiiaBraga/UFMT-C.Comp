package Ex3_15;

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
        account1.displayAccount(account1);
        account2.displayAccount(account2);
        
        //deposita na conta 1
        System.out.print("Digite o valor a deposita na conta 1: "); 
        double depositAmount = input.nextDouble(); // obtém a entrada do usuário
        System.out.printf("%nAdicionando %.2f na conta 1%n%n", depositAmount);
        account1.deposit(depositAmount); // adiciona o saldo de account1

        // exibe os saldos
        account1.displayAccount(account1);
        account2.displayAccount(account2);

        //deposita na conta 2
        System.out.print("Digite o valor a deposita na conta 2: "); 
        depositAmount = input.nextDouble(); // obtém a entrada do usuário
        System.out.printf("%nAdicionando %.2f na conta 2%n%n", depositAmount);
        account2.deposit(depositAmount); // adiciona o saldo de account1

        // exibe os saldos novamente
        account1.displayAccount(account1);
        account2.displayAccount(account2);

    }
        
}
