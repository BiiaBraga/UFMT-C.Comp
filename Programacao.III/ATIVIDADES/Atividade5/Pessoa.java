 import java.util.Date;

//classe hospital
public class Pessoa {

    //INSTANCIAS
    private String nome;
    private Date dataNascimento;
    private Endereco endereco;

    //MÉTODOS
    //construtor
    public Pessoa(String nome, Date dataNascimento, Endereco endereco){
        this.nome = nome;
        this.dataNascimento = dataNascimento;
        this.endereco = endereco;
    }
    //metodo set name
    public void setName(String nome){
        this.nome = nome;
    }
    //metodo get name
    public String getName(){
        return nome;
    }
    //metodo set Date
    public void setDate(Date dataNascimento){
        this.dataNascimento = dataNascimento;
    }
    //metodo get date
    public Date getDate(){
        return dataNascimento;
    }
    //metodo set endereco
    public void setEndereco(Endereco endereco){
        this.endereco = endereco;
    }
    //metodo get endereco
    public Endereco getEndereco(){
        return endereco;
    }

}
 