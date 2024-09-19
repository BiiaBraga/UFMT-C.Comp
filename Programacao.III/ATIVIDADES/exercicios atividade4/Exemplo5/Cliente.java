package Exemplo5;

public class Cliente extends Pessoa {

	//instancias
	private String endereco;

	//Construtor de Cliente
	public Cliente(int codigo, String nome, String endereco) {
		super(codigo, nome);
		this.endereco = endereco;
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