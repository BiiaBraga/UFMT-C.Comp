//INSTRUÇÃO ASSISTIDA POR COMPUTADOR
//EXERCÍCIOS DO CAP.6 DO LIVRO
//(6.35)(6.36)(6.37)(6.38)(6.39)

import java.util.Scanner;
import java.security.SecureRandom;

public class Main {

    public static void main(String[] args) {

        //declaração das variaveis
        int cont = 0;
        int number1;
        int number2;
        int answer = 0;
        double answerDiv = 0;
        int right = 0;
        int level;
        int operation;
        int verificationLevel;
        int verificationOperation;

        //cria Scanner usado para o nivel e para a operação
        Scanner inputLevel = new Scanner(System.in);
        Scanner inputOperation = new Scanner (System.in);

        //Saida onde o usuario escolhe a operação aritmetica que quer (6.39)------------------------------
        System.out.println("Choose a arithmetic operation:");
        System.out.println("1. Addition");
        System.out.println("2. Subtraction");
        System.out.println("3. Multiplication");
        System.out.println("4. Division");
        System.out.println("5. All operations");
        operation = inputOperation.nextInt();

        //obriga o usuario a escolhar um operador valido (6.39)------------------------------------------
        if (operation == 1 || operation == 2 || operation == 3 || operation == 4 || operation == 5){
            verificationOperation = 1;
        } else {
            verificationOperation = 0;
        }
        while(verificationOperation == 0){
            System.out.println("Invalid option! Try again");
            operation = inputOperation.nextInt();
            if (operation == 1 || operation == 2 || operation == 3 || operation == 4 || operation == 5){
                verificationOperation = 1;
            } 
        }

        //Saida onde o usuario escolhe o nível que quer (6.38)-------------------------------------------
        System.out.println("Choose a level:");
        System.out.println("1. Easy");
        System.out.println("2. Normal");
        System.out.println("3. Hard");
        System.out.println("Option:");
        level = inputLevel.nextInt();
        
        //obriga o usuario a escolhar um nivel valido (6.38)---------------------------------------------
        if (level == 1 || level == 2 || level == 3){
            verificationLevel = 1;
        } else {
            verificationLevel = 0;
        }
        while(verificationLevel == 0){
            System.out.println("Invalid option! Try again");
            level = inputLevel.nextInt();
            if (level == 1 || level == 2 || level == 3){
                verificationLevel = 1;
            } 
        }

        //laço que faz o usuario resolver 10 contas antes do resultado
        while (cont < 10) {    
            
            //cria Scanner
            Scanner inputAnswer = new Scanner(System.in);
            
            //cria os numeros de acordo com o nivel de dificuldade (6.38)---------------------------------
            if(level == 1){
                number1 = RandomNumbers.RandomOneN();
                number2 = RandomNumbers.RandomOneN();
            } else if(level == 2){
                number1 = RandomNumbers.RandomTwoN();
                number2 = RandomNumbers.RandomTwoN();
            } else {
                number1 = RandomNumbers.RandomThreeN();
                number2 = RandomNumbers.RandomThreeN();
            }
            
            //faz a conta de acordo com a operação que vc escolheu (6.39)----------------------------------
            switch(operation){
                case 1:
                    //saida q mostra a conta para o usuario
                    System.out.printf(" %nQuanto é %d mais %d?%n", number1, number2);
                    answer = inputAnswer.nextInt();
                    right = VerificationAccount.AdditionVerification(answer, number1, number2, right);
                    break;
                case 2:
                    //saida q mostra a conta para o usuario
                    System.out.printf(" %nQuanto é %d menos %d?%n", number1, number2);
                    answer = inputAnswer.nextInt();
                    right =VerificationAccount.SubtrationVerification(answer, number1, number2, right);
                    break;
                case 3:
                    //saida q mostra a conta para o usuario
                    System.out.printf(" %nQuanto é %d vezes %d?%n", number1, number2);
                    answer = inputAnswer.nextInt();
                    right = VerificationAccount.MultiplicationVerification(answer, number1, number2, right);
                    break;
                case 4:
                    //saida q mostra a conta para o usuario
                    System.out.printf(" %nQuanto é %d divido por %d?%n", number1, number2);
                    answerDiv = inputAnswer.nextDouble();
                    right =VerificationAccount.DivisionVerification(answerDiv, number1, number2, right);
                    break;
                case 5:
                    //saida q mostra a conta para o usuario
                    SecureRandom random = new SecureRandom();
                    int RandomOperation = random.nextInt(4);

                    switch (RandomOperation) {
                        case 0:
                            //saida q mostra a conta para o usuario
                            System.out.printf(" %nQuanto é %d mais %d?%n", number1, number2);
                            answer = inputAnswer.nextInt();
                            right = VerificationAccount.AdditionVerification(answer, number1,number2, right);
                            break;
                        case 1:
                            //saida q mostra a conta para o usuario
                            System.out.printf(" %nQuanto é %d menos %d?%n", number1, number2);
                            answer = inputAnswer.nextInt();
                            right = VerificationAccount.SubtrationVerification(answer, number1,number2, right);
                            break;
                        case 2:
                            //saida q mostra a conta para o usuario
                            System.out.printf(" %nQuanto é %d vezes %d?%n", number1, number2);
                            answer = inputAnswer.nextInt();
                            right = VerificationAccount.MultiplicationVerification(answer, number1,number2, right);
                            break;
                        case 3:
                            //saida q mostra a conta para o usuario
                            System.out.printf(" %nQuanto é %d dividido por %d?%n", number1, number2);
                            answer = inputAnswer.nextInt();
                            right = VerificationAccount.DivisionVerification(answerDiv, number1,number2, right);
                            break;
                    }//fim do segundo switch
              
                }//fim do primeiro switch
        
            cont += 1; 
        } // fim do while

        //chama metodo que calcula porcentagem
        CalculaPorcent.Porcent(right, cont);

    }//fim da main

}

