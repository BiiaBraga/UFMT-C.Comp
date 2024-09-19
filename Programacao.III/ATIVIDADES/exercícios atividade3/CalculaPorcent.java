//CALCULA A PORCENTAGEM DE ACERTO E ERRO E IMPRIME DE ACORDO COM PORCENTAGEM
//QUESTÃO 6.37 DO CAP.6

public class CalculaPorcent {
    public static void Porcent(int right, int cont){

        double porcentagem = (double) right/cont *100;

            if(porcentagem < 75){
                System.out.printf("%nPeça ajuda a um professor.%n");
            }else{
                System.out.printf("%nParabéns, você está pronto para avança para o proximo nivel!%n");
            }
    }
}
