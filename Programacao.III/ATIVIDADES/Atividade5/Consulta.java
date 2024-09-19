import java.util.Date;

public class Consulta {

    //INSTANCIAS
    private Paciente paciente;
    private Medico medico;
    private Date data;

    //MÉTODOS
    //construtor
    public Consulta(Paciente paciente, Medico medico, Date data) {
        this.paciente = paciente;
        this.medico = medico;
        this.data = data;
    }
    //metodo getPaciente
    public Paciente getPaciente() {
        return paciente;
    }
    //metodo setPaciente
    public void setPaciente(Paciente paciente) {
        this.paciente = paciente;
    }
    //metodo getMedico
    public Medico getMedico() {
        return medico;
    }
    //metodo setMedico
    public void setMedico(Medico medico) {
        this.medico = medico;
    }
    //metodo getData
    public Date getData() {
        return data;
    }
    //metodo setData
    public void setData(Date data) {
        this.data = data;
    }


    //metodo marcar
    public void marcar(Medico medico, Paciente paciente, Date data){}
    //metodo cancelar
    public void cancelar(Consulta consulta){}
    //metodo Pesquisar por paciente
    public Consulta[] PesquisarPorPaciente(Paciente paciente){}
    
}
