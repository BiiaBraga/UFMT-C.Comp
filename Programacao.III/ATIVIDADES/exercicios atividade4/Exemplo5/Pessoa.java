package Exemplo5;

public class Pessoa {

	//instancias
    private int codigo;
	private String nome;
	
	//Construtor de pessoa
	public Pessoa(int codigo, String nome) {
		this.codigo = codigo;
		this.nome = nome;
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

	//setNome
	public void setNome(String nome) {
		this.nome = nome;
	}
    
}
