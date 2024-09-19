package Exemplo4;

public class Cliente {

    //instancias
    private int codigo;
	private String nome;
	private String endereco;
	private float percentualDescontoClienteEspecial;

    //construtor de cliente
	public Cliente(int codigo, String nome, String endereco) {
		this.codigo = codigo;
		this.nome = nome;
		this.endereco = endereco;
		this.percentualDescontoClienteEspecial = 0;
	}
	
    //construtor de cliente especial com desconto
	public Cliente(int codigo, String nome, String endereco, float percentualDescontoClienteEspecial) {
		this.codigo = codigo;
		this.nome = nome;
		this.endereco = endereco;
		this.percentualDescontoClienteEspecial = percentualDescontoClienteEspecial;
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

    //getEndereco
	public String getEndereco() {
		return endereco;
	}

    //setEndereco
	public void setEndereco(String endereco) {
		this.endereco = endereco;
	}

    //getPercentualDescontoClienteEspecial
	public float getPercentualDescontoClienteEspecial() {
		return percentualDescontoClienteEspecial;
	}

    //setPercentualDescontoClienteEspecial
	public void setPercentualDescontoClienteEspecial(float percentualDescontoClienteEspecial) {
		this.percentualDescontoClienteEspecial = percentualDescontoClienteEspecial;
	}
	
    //metodo que calcula desconto do pedido
	public float calculaDescontoPedido(float totalPedido) {
		return totalPedido * percentualDescontoClienteEspecial;
	}
    
}
