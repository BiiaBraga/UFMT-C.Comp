from rpyc.utils import server
import rpyc

# Dados simulados de vendas em memória
# Cada filial tem uma lista de (produto, quantidade, preco)
VENDAS = {
    "A": [
        {"produto": "Arroz", "quantidade": 10, "preco": 20.0},
        {"produto": "Feijão", "quantidade": 5, "preco": 8.0},
        {"produto": "Macarrão", "quantidade": 15, "preco": 5.0},
    ],
    "B": [
        {"produto": "Leite", "quantidade": 20, "preco": 4.5},
        {"produto": "Café", "quantidade": 8, "preco": 15.0},
        {"produto": "Açúcar", "quantidade": 12, "preco": 6.0},
    ],
}

class ServicoVendas(rpyc.Service):

    def exposed_ObterTotalVendasDiarias(self, filialId):
        """Retorna o valor total das vendas do dia para a filial"""
        if filialId not in VENDAS:
            return f"Filial {filialId} não encontrada."

        total = sum(item["quantidade"] * item["preco"] for item in VENDAS[filialId])
        return total

    def exposed_ListarProdutosMaisVendidos(self, filialId, quantidade):
        """Retorna os produtos mais vendidos da filial"""
        if filialId not in VENDAS:
            return f"Filial {filialId} não encontrada."

        # Ordena pelos mais vendidos
        produtos_ordenados = sorted(
            VENDAS[filialId], key=lambda x: x["quantidade"], reverse=True
        )
        # Retorna só os nomes
        return [p["produto"] for p in produtos_ordenados[:quantidade]]

if __name__ == "__main__":
    server.OneShotServer(
        ServicoVendas,
        hostname="0.0.0.0", port=8888
    ).start()
