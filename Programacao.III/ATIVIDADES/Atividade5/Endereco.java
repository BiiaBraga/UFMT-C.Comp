//classe endereço
public class Endereco {

    //INSTANCIAS
    private String logradouro;
    private int numero;
    private String bairro;
    private int CEP;

    //METODOS
    //construtor
    public Endereco(String logradouro, int numero, String bairro, int CEP) {
        this.logradouro = logradouro;
        this.numero = numero;
        this.bairro = bairro;
        this.CEP = CEP;
    }
    //metodo setLogradouto
    public void setLogradouro(String logradouro) {
        this.logradouro = logradouro;
    }
    //metodo getLogradouro
    public String getLogradouro(){
        return logradouro;
    }
    //metodo setNumero
    public void setNumero (int numero) {
        this.numero = numero;
    }
    //metodo getNumero
    public int getNumero(){
        return numero;
    }
    //metodo setBairro
    public void setBairro(String bairro){
        this.bairro = bairro;
    }
    //metodo getBairro
    public String getBairro(){
        return bairro;
    }
    //metodo setCEP
    public void setCEP(int CEP){
        this.CEP = CEP;
    }
    //metodo getCEP
    public int getCEP(){
        return CEP;
    }
   
}
