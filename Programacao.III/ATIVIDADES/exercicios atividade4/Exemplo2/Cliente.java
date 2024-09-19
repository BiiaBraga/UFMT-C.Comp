package Exemplo2;

public class Cliente {

    //instancias
    private int codigo;
	private String nome;
	private String endereco;
	
    //construtor de Cliente
	public Cliente(int codigo, String nome, String endereco) {
		this.codigo = codigo;
		this.nome = nome;
		this.endereco = endereco;
	}

    //getCodigo
	public int getCodigo() {
		return codigo;
	}

    //setCodigo
	public void setCodigo(int codigo) {
		this.codigo = codigo;
	}

    //getNome
	public String getNome() {
		return nome;
	}

    //aetNome
	public void setNome(String nome) {
		this.nome = nome;
	}

    //getEndereco
	public String getEndereco() {
		return endereco;
	}

    //setEndereco
	public void setEndereco(String endereco) {
		this.endereco = endereco;
	}
    
}
