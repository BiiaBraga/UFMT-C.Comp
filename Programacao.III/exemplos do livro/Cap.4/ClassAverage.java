import java.util.Scanner; 

public class ClassAverage {

    public static void main (String[] args){

        //cria Scanner
        Scanner input = new Scanner(System.in);

        //variaveis
        double total = 0.0;
        int cont = 0;
        double nota = 0;

        System.out.printf("Insira -1 para sair!%n");

        //laço para contador
        while (nota != -1){
            System.out.printf("Insira a nota do aluno %d:%n", cont+1);
            nota = input.nextDouble();

            if ((nota < 0.0 || nota > 10.0) && (nota != -1) ){
                while (nota < 0.0 || nota > 10.0){
                    System.out.println("[ERRO] NOTA INVALIDA!");
                    System.out.printf("Insira a nota do aluno %d novamente:%n", cont+1);
                    nota = input.nextDouble();
                }
                total = total + nota;
                cont++;
            } else {
                if (nota != -1){
                    total = total + nota;
                    cont++;
                } else{
                    total = total;
                }
                
            }   

        }

        if (cont != 0){

            double media = total / cont;
            System.out.printf("A media da notas dos %d alunos da sala eh: %.2f!%n", cont, media);

        } else {
            System.out.println("Nenhuma nota foi inserida!");
        }
    }
}
