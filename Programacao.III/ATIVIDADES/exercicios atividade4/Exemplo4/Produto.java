package Exemplo4;

public class Produto {
    
    //instancias
    private int codigo;
	private String nome;
	private int estoque;
	private float valor;

    //construtor de produto
	public Produto(int codigo, String nome, int estoque, float valor) {
		this.codigo = codigo;
		this.nome = nome;
		this.estoque = estoque;
		this.valor = valor;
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

    //getEstoque
	public int getEstoque() {
		return estoque;
	}

    //setEstoque
	public void setEstoque(int estoque) {
		this.estoque = estoque;
	}

    //getValor
	public float getValor() {
		return valor;
	}

    //setValor
	public void setValor(float valor) {
		this.valor = valor;
	}
	
    //att estoque
	public void entradaEstoque(int quantidade) {
		estoque += quantidade;
	}
	
    //att estoque
	public void saidaEstoque(int quantidade) {
		estoque -= quantidade;
	}

}
