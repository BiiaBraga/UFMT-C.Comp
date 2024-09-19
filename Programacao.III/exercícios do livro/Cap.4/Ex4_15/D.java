public class D {
    public static void main(String[] args){

        int y = 10; //adicionei as variaveis/ iniciei y com valor 10 para decrementar até 0

        while (y > 0) { 
            System.out.println(y); 
            --y; //tirei o ++ (estava fazendo um loop infinito) e coloquei -- para ir decrementando
        }
    }
}
