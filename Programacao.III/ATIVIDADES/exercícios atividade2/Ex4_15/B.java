public class B {
    public static void main(String[] args){

        int x = 1, total = 0; //iniciei total com 0, para o valor n seja aleatorio

        while (x <= 10) { 
            total += x; 
            ++x; 
        }

        System.out.printf("x é %d e total é %d%n", x, total); //para confirmar valores
    }
}
