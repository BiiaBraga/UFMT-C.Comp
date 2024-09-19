//CALCULA A PORCENTAGEM DE ACERTO E ERRO E IMPRIME DE ACORDO COM PORCENTAGEM
//QUESTÃO 6.35 E 6.39 DO CAP.6

import java.security.SecureRandom;

//metodo que verifica adição
public class VerificationAccount {

    //metodo que verifica adição (6.39)
    public static int AdditionVerification(int answer, int number1, int number2, int right) {

        SecureRandom randomNumberAdd = new SecureRandom();

        if (answer == number1 + number2) {
            RandomAnswer.respostasCertas(randomNumberAdd.nextInt(4));
            right++;

        } else {
            RandomAnswer.respostasErradas(randomNumberAdd.nextInt(4));
        }  

        return right;
    }

    //metodo que verifica subtração (6.39)
    public static int SubtrationVerification(int answer, int number1, int number2, int right) {

        SecureRandom randomNumberSub = new SecureRandom();

        if (answer == number1 - number2) {
            RandomAnswer.respostasCertas(randomNumberSub.nextInt(4));
            right++;

        } else {
            RandomAnswer.respostasErradas(randomNumberSub.nextInt(4));
        }  

        return right;
    }

    //metodo que verifica multiplicação (6.35)
    public static int MultiplicationVerification(int answer, int number1, int number2, int right) {

        SecureRandom randomNumberMult = new SecureRandom();

        if (answer == number1 * number2) {
            RandomAnswer.respostasCertas(randomNumberMult.nextInt(4));
            right++;

        } else {
            RandomAnswer.respostasErradas(randomNumberMult.nextInt(4));
        }  

        return right;
    }

    //metodo que verifica divisão (6.39)
    public static int DivisionVerification(double answer, int number1, int number2, int right) {

        SecureRandom randomNumberDiv = new SecureRandom();

        if (answer - ((double) number1 / (double)number2) < 0.1) {
            RandomAnswer.respostasCertas(randomNumberDiv.nextInt(4));
            right++;

        } else {
            RandomAnswer.respostasErradas(randomNumberDiv.nextInt(4));
        }  

        return right;
    }

}