package Exemplo5;

public class ItemVenda {

	//instancias
    private int quantidade;
	private Produto produto;
	private float percentualDesconto;

	//Construtor de ItemVenda
	public ItemVenda(int quantidade, Produto produto, float percentualDesconto) {
		this.quantidade = quantidade;
		this.produto = produto;
		this.percentualDesconto = percentualDesconto;
	}

	//getQuantidade
	public int getQuantidade() {
		return quantidade;
	}

	//setQuantidade
	public void setQuantidade(int quantidade) {
		this.quantidade = quantidade;
	}

	//getProduto
	public Produto getProduto() {
		return produto;
	}

	//setProduto
	public void setProduto(Produto produto) {
		this.produto = produto;
	}
	
	//getPercentualDesconto
	public float getPercentualDesconto() {
		return percentualDesconto;
	}

	//setPercentualDesconto
	public void setPercentualDesconto(float percentualDesconto) {
		this.percentualDesconto = percentualDesconto;
	}

	//metodo que calcula valor total do item sem desconto
	public float calcularValorTotalItemSemDesconto() {
		return quantidade * produto.getValor();
	}
	
	//metodo que calcula desconto do item
	public float calcularDescontoItem() {
		float totalItem = calcularValorTotalItemSemDesconto();
		float desconto = totalItem * percentualDesconto;
		return desconto;
	}
	
	//metodo que calcula valor total do item
	public float calcularValorTotalItem() { 
		return calcularValorTotalItemSemDesconto() - calcularDescontoItem();
	}
    
}
