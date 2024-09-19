import java.util.Date;

public class Procedimento {

    //INSTANCIA
    private Paciente paciente;
    private Medico[] medicos;
    private Date data;
    private Sala sala;
    private double valor;
    private int tempoDuracao;

    //MÉTODOS
    //construtor
    public Procedimento(){}
    public Procedimento(Paciente paciente, Medico[] medicos, Date data, Sala sala, double valor, int tempoDuracao) {
        this.paciente = paciente;
        this.medicos = medicos;
        this.data = data;
        this.sala = sala;
        this.valor = valor;
        this.tempoDuracao = tempoDuracao;
    }
    //metodo getPaciente
    public Paciente getPaciente() {
        return paciente;
    }
    //metodo setPaciente
    public void setPaciente(Paciente paciente) {
        this.paciente = paciente;
    }
    //metodo getMedicos
    public Medico[] getMedicos() {
        return medicos;
    }
    //metodo setMedicos
    public void setMedicos(Medico[] medicos) {
        this.medicos = medicos;
    }
    //metodo getData
    public Date getData() {
        return data;
    }
    //metodo setData
    public void setData(Date data) {
        this.data = data;
    }
    //metodo getSala
    public Sala getSala() {
        return sala;
    }
    //metodo setSala
    public void setSala(Sala sala) {
        this.sala = sala;
    }
    //metodo getValor
    public double getValor() {
        return valor;
    }
    //metodo setValor
    public void setValor(double valor) {
        this.valor = valor;
    }
    //metodo getTempoDuracao
    public int getTempoDuracao() {
        return tempoDuracao;
    }
    //metodo setTempoDuracao
    public void setTempoDuracao(int tempoDuracao) {
        this.tempoDuracao = tempoDuracao;
    }


    //metodo marcar
    public void marcar(Medico medico, Paciente paciente, Date data){}
    //metodo cancelar
    public void cancelar(Procedimento procedimento){}
    //metodo pesquisar por medico
    public Procedimento PesquisarPorMedico(Medico medico){
        //inicializa um procedimento para retornar para que o retorno n tenha erro
        Procedimento procedimento = new Procedimento(getPaciente(), getMedicos(), getData(), getSala(), getValor(), getTempoDuracao());
        return procedimento;
    }
    //metodo calcular total
    public static double calcularTotal(){
        double a = 0.0;
        return a;
    }
  
}
