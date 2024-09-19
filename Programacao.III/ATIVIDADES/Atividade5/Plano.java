//classe plano
public class Plano {
  
    //INSTANCIAS
    private String nome;
    private double mensalidade;

    //MÉTODOS
    //construtor
    public Plano (String nome, double mensalidade){
        this.nome = nome;
        this.mensalidade = mensalidade;
    }
    //método setName
    public void setName(String nome){
        this.nome = nome;
    }
    //metodos getName
    public String getName(){
        return nome;
    }
    //metodos setMensalidade
    public void setMensalidade(double mensalidade){
        this.mensalidade = mensalidade;
    }
    //metodos getmensalidade
    public double getMensalidade(){
        return mensalidade;
    }

}
