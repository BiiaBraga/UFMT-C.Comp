package Exemplo2;

public class Pedido {

    //instancias
    private Cliente cliente;
	private Vendedor vendedor;
	private ItemVenda[] itens;

    //construtor de pedido
	public Pedido(Cliente cliente, Vendedor vendedor, ItemVenda[] itens) {
		this.cliente = cliente;
		this.vendedor = vendedor;
		this.itens = itens;
	}

    //getCliente
	public Cliente getCliente() {
		return cliente;
	}

    //setCliente
	public void setCliente(Cliente cliente) {
		this.cliente = cliente;
	}

    //getVendedor
	public Vendedor getVendedor() {
		return vendedor;
	}

    //setVendedor
	public void setVendedor(Vendedor vendedor) {
		this.vendedor = vendedor;
	}

    //getItens
	public ItemVenda[] getItens() {
		return itens;
	}

    //setItens
	public void setItens(ItemVenda[] itens) {
		this.itens = itens;
	}

    //metodo que calcula valor total do pedido
	public float calcularValorTotalPedido() {
		float valorTotal = 0;
		for (ItemVenda item : itens) {
			valorTotal = valorTotal + item.calcularValorTotalItem();
		}
		return valorTotal;
	}

    //metodo que calcula comissao
	public float calcularComissaoPedido() {
		return calcularValorTotalPedido() * vendedor.getPercentualComissao();
	}

    //metodoque realiza venda
	public void realizarVenda() {

		// Remover os produtos vendidos do estoque
		for (ItemVenda itemVenda : getItens()) {
			Produto produto = itemVenda.getProduto();
			String nomeProduto = produto.getNome();
			float valorProduto = produto.getValor();
			int estoqueProduto = produto.getEstoque();
			int qtdeItem = itemVenda.getQuantidade();
			float totalItem = itemVenda.calcularValorTotalItem();
			produto.saidaEstoque(qtdeItem);
			System.out.println("Item Pedido: Produto:");
			System.out.println("  Nome do produto  = " + nomeProduto);
			System.out.println("  Estoque Anterior = " + estoqueProduto);
			System.out.println("   Quantidade Item = " + qtdeItem);
			System.out.println("             Valor = " + valorProduto);
			System.out.println("        Total Item = " + totalItem);
		}

		// Busca nome do vendedor e calcula comiss�o do vendedor:
		float percentualComissao = getVendedor().getPercentualComissao();
		String nomeVendedor = getVendedor().getNome();
		System.out.println("Nome do Vendedor: " + nomeVendedor);
		System.out.println("Percentual de Comissão: " + percentualComissao);

		// Busca nome do cliente:
		String nomeCliente = getCliente().getNome();
		String enderecoCliente = getCliente().getEndereco();
		System.out.println("Nome do Cliente: " + nomeCliente);
		System.out.println("Endereço do Cliente: " + enderecoCliente);

		// Acessa dados totais:
		float totalPedido = calcularValorTotalPedido();
		float totalComissao = calcularComissaoPedido();
		System.out.println("Valor Total do pedido: " + totalPedido);
		System.out.println("Valor Total da Comissão: " + totalComissao);
	}
    
}
