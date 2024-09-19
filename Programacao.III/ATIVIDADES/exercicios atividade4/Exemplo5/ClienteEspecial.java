package Exemplo5;

public class ClienteEspecial extends Cliente {

	//instancias
	private float percentualDescontoClienteEspecial;

	//Construtor de Cliente Especial
	public ClienteEspecial(int codigo, String nome, String endereco,
			float percentualDescontoClienteEspecial) {
		super(codigo, nome, endereco);
		this.percentualDescontoClienteEspecial = percentualDescontoClienteEspecial;
	}

	//getPercentualDescontoClienteEspecial
	public float getPercentualDescontoClienteEspecial() {
		return percentualDescontoClienteEspecial;
	}

	//setPercentualDescontoClienteEspecial
	public void setPercentualDescontoClienteEspecial(float percentualDescontoClienteEspecial) {
		this.percentualDescontoClienteEspecial = percentualDescontoClienteEspecial;
	}

	//metodo que calcula desconto
	public float calculaDescontoPedido(float totalPedido) {
		return totalPedido * percentualDescontoClienteEspecial / 100;
	}
}
