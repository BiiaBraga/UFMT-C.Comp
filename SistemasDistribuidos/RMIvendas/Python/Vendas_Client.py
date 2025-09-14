import rpyc

def cliente_monitoramento():
    conn = rpyc.connect("localhost", 8888)

    filial = "A"
    total = conn.root.ObterTotalVendasDiarias(filial)
    print(f"Vendas totais da Filial {filial}: R$ {total:.2f}")

    mais_vendidos = conn.root.ListarProdutosMaisVendidos(filial, 2)
    print(f"Produtos mais vendidos na Filial {filial}: {mais_vendidos}")

    filial = "B"
    total = conn.root.ObterTotalVendasDiarias(filial)
    print(f"Vendas totais da Filial {filial}: R$ {total:.2f}")

    mais_vendidos = conn.root.ListarProdutosMaisVendidos(filial, 3)
    print(f"Produtos mais vendidos na Filial {filial}: {mais_vendidos}")

    conn.close()

if __name__ == "__main__":
    cliente_monitoramento()
