import java.util.Date;

public class Paciente extends Pessoa {

    //INSTANCIAS
    private String CPF;
    private Plano plano;

    //MÉTODOS
    //construtor
    public Paciente(String nome, Date dataNascimento, Endereco endereco, String CPF, Plano plano){
        super(nome, dataNascimento, endereco);
        this.CPF = CPF;
        this.plano = plano;
    }
    //metodo getCPF
    public String getCPF() {
        return CPF;
    }
    //metodo setCPF
    public void setCPF(String CPF) {
        this.CPF = CPF;
    }
    //metodo getPlano
    public Plano getPlano() {
        return plano;
    }
    //metodo setPlano
    public void setPlano(Plano plano) {
        this.plano = plano;
    }


    public void cadastrar(Paciente paciente){}
    public void alterar(Paciente paciente){}
    public void excluir(Paciente paciente){}
    public Paciente consultar (String CPF){
        //inicializo um paciente para que o retorno n tenha erro
        Paciente paciente = new Paciente (getName(),getDate(), getEndereco(), getCPF(), getPlano());
        return paciente;
    }
    public Paciente[] consultar(String nome, Date dataNascimento){}
    
}
