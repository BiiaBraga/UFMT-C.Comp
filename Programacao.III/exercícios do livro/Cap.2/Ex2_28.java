//EXERCICIO 2.28 do livro JAVA

import java.util.Scanner;
import java.lang.Math;

//classe Ex2_28
public class Ex2_28 {

    public static void main(String[] args) {

        //cria o Scanner
        Scanner input = new Scanner (System.in);

        //variaveis
        int raio;
        int diametro;
        double area;
        double circunferencia;

        //entradas e saidas
        System.out.println("Digite o valor do raio: ");
        raio = input.nextInt();

        //calcula e imprime o diametro
        diametro = 2 * raio;
        System.out.printf("O diametro eh %d%n", diametro);

        //calcula e imprime a circunferencia
        circunferencia = 2 * Math.PI * raio;
        System.out.printf("A circuferencia eh %f%n", circunferencia);

        //calcula e imprime a area
        area = Math.PI * (raio * raio);
        System.out.printf("A area eh %f%n", area);

    } // fim do metodo main

} // fim da classe Ex2_28