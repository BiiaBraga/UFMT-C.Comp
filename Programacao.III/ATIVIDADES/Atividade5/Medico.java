import java.util.Date;

public class Medico extends Pessoa{

    //INSTANCIAS
    private int CRM;
    private Especialidades[] especialidade;
    private double valorHora;

    //MÉTODOS
    //construtor
    public Medico(String nome, Date dataNascimento, Endereco endereco, int CRM, Especialidades[] especialidade,double valorHora) {
        super(nome, dataNascimento, endereco);
        this.CRM = CRM;
        this.especialidade = especialidade;
        this.valorHora = valorHora;
    }

    //metodo getCMR
    public int getCRM() {
        return CRM;
    }
    //metodos setCMR
    public void setCRM(int CRM) {
        this.CRM = CRM;
    }
    //metodo getEspecialidade
    public Especialidades[] getEspecialidade() {
        return especialidade;
    }
    //metodo setEspecialidade
    public void setEspecialidade(Especialidades[] especialidade) {
        this.especialidade = especialidade;
    }
    //metodo getValorHora
    public double getValorHora() {
        return valorHora;
    }
    //metodo setValorHora
    public void setValorHora(double valorHora) {
        this.valorHora = valorHora;
    }

    //metodo cadastrar
    public void cadastrar(Medico medico){}
    //metodo alterar
    public void alterar(Medico medico){}
    //metodo excluir
    public void excluir(Medico medico){}
    //metodo consultar por CMR
    public Medico consultar(int CRM){
        //inicializo um medico para que o retorno n tenha erro
        Medico medico = new Medico (getName(),getDate(), getEndereco(), getCRM(), getEspecialidade(), getValorHora());
        return medico;
    }
    //metodo consultar por nome
    public Medico[] consultar(String nome) {}

    

}
