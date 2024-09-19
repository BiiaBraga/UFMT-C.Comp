public class Increment {

    public static void main(String[] args) {

        // demonstra o operador de pós-incremento
        int c = 5; 
        
        System.out.printf("C before postincrement: %d%n", c); // imprime 5
        System.out.printf("Postincrementing c: %d%n", c++); // imprime 5
        System.out.printf("C after postincrement: %d%n", c); // imprime 6 

        System.out.println(); // pula uma linha

        // demonstra o operador de pré-incremento
        c = 5; 

        System.out.printf("C before preincrement: %d%n", c); // imprime 5
        System.out.printf("Preincrementing c: %d%n", ++c); // imprime 6
        System.out.printf("C after preincrement: %d%n", c); // imprime 6 

    } 
}
