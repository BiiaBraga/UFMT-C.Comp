package Exemplo4;

public class ItemVenda {

    //instancias
    private int quantidade;
	private Produto produto;
	private float percentualDesconto;

    //construtor de ItemVendas
	public ItemVenda(int quantidade, Produto produto, float percentualDesconto) {
		this.quantidade = quantidade;
		this.produto = produto;
		this.percentualDesconto = percentualDesconto;
	}

    //getQuatidades
	public int getQuantidade() {
		return quantidade;
	}

    //SetQuatidades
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
	
    //getPercenctualDesconto
	public float getPercentualDesconto() {
		return percentualDesconto;
	}

    //setPercenctualDesconto
	public void setPercentualDesconto(float percentualDesconto) {
		this.percentualDesconto = percentualDesconto;
	}

    //metodo que calcula valor total sem o deconto
	public float calcularValorTotalItemSemDesconto() {
		return quantidade * produto.getValor();
	}
	
    //metodo que calcula o deconnto
	public float calcularDescontoItem() {
		float totalItem = calcularValorTotalItemSemDesconto();
		float desconto = totalItem * percentualDesconto;
		return desconto;
	}
	
    //metodo que calcula valor total com o deconto
	public float calcularValorTotalItem() { 
		return calcularValorTotalItemSemDesconto() - calcularDescontoItem();
	}
    
}
