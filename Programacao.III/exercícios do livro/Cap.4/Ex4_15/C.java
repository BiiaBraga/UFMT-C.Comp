public class C {
    public static void main(String[] args){

        int x = 1, total = 0; //adicionei as variaveis

        while (x <= 100){ //adicionei as chaves
            total += x; 
            ++x; 
        }

        System.out.printf("x é %d e total é %d%n", x, total); //para conferir valores
    }
}
