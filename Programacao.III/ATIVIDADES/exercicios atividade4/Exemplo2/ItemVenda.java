package Exemplo2;

public class ItemVenda {

    //intancias
    private int quantidade;
	private Produto produto;

    //construtor de itemVenda
	public ItemVenda(int quantidade, Produto produto) {
		this.quantidade = quantidade;
		this.produto = produto;
	}

    //getQuatidade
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
	
    //metodo que calcula valor total do item
	public float calcularValorTotalItem(){
		return quantidade * produto.getValor(); 
	}
    
}
