//GERA NÚMEROS ALEATÓRIOS
//QUESTÃO 6.35 E 6.38 DO CAP.6

import java.security.SecureRandom;

public class RandomNumbers {

    //metodo q gera numeros aleatórios com um digito(3.35)
    public static int RandomOneN() {
        
        int number;
        SecureRandom Random = new SecureRandom();
        number = 1 + Random.nextInt(9);
        return number;
        
    }

    //metodo q gera numeros aleatórios com dois digitos(3.38)
    public static int RandomTwoN() {
        
        int number;
        SecureRandom Random = new SecureRandom();
        number = 1 + Random.nextInt(99);
        return number;
        
    }

    //metodo q gera numeros aleatórios com tres digitos(3.38)
    public static int RandomThreeN() {
        
        int number;
        SecureRandom Random = new SecureRandom();
        number = 1 + Random.nextInt(999);
        return number;
        
    }
    
}
