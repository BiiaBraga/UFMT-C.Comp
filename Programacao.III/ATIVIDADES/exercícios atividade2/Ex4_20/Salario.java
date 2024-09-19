package Ex4_20;

public class Salario {

    //Declaração de instancia-------------------------------------------------------
    private String nome;
    private int horas, sal;

    //Construtor--------------------------------------------------------------------
    public Salario (String nome, int horas, int sal){
        this.nome = nome;

        if(horas > 0){
            this.horas = horas;
        }

        if (sal > 0){
            this.sal = sal;
        }
    }

    //metodos set--------------------------------------------------------------------
    public void setNome(String nome){ this.nome = nome;}
    public void setHoras(int dia){ this.horas = horas;}
    public void setSal(int mes){ this.sal = sal;}

    //metodos get--------------------------------------------------------------------
    public String getNome(){return nome;}
    public int getHoras(){return horas;}
    public int getSal(){return sal;}
    
    //metodo que calcula o salario Bruto--------------------------------------------
    public int salBruto(int horas, int sal){
        int salBruto;
        if (horas < 40){
            salBruto = horas * sal;
        } else {
            salBruto =(int) ((40 * sal) + ((horas - 40)*(sal + sal * 0.5)));
        }
        
        return salBruto;
    }

    //metodo que imprime
    public void imprime(Salario funcionario){
        //imprime as informações do funcionario1
        System.out.printf("%nnome: %s%n", funcionario.getNome());
        System.out.printf("Horas trabalhadas semana passada: %d%n", funcionario.getHoras());
        System.out.printf("Salario por hora: %d%n", funcionario.getSal());
        System.out.printf("Salario bruto: %d%n%n", funcionario.salBruto(funcionario.getHoras(), funcionario.getSal()));
        System.out.println("---------------------------------------------------------------------------------\n\n");
    
    }
}
