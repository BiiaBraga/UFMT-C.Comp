import java.util.*;

public class MonitoramentoHandler {
    private Map<String, List<String>> vendasPorFilial;

    public MonitoramentoHandler() {
        vendasPorFilial = new HashMap<>();

        // Simulação de vendas
        vendasPorFilial.put("FilialA", Arrays.asList("Arroz", "Feijão", "Arroz", "Macarrão", "Arroz", "Feijão"));
        vendasPorFilial.put("FilialB", Arrays.asList("Leite", "Pão", "Leite", "Café", "Pão", "Leite"));
    }

    public double obterTotalVendasDiarias(String filialId) {
        List<String> vendas = vendasPorFilial.getOrDefault(filialId, new ArrayList<>());
        return vendas.size() * 10.0; // cada produto = 10,00
    }

    public List<String> listarProdutosMaisVendidos(String filialId, int quantidade) {
        List<String> vendas = vendasPorFilial.getOrDefault(filialId, new ArrayList<>());

        Map<String, Integer> contagem = new HashMap<>();
        for (String produto : vendas) {
            contagem.put(produto, contagem.getOrDefault(produto, 0) + 1);
        }

        return contagem.entrySet()
                .stream()
                .sorted((a, b) -> b.getValue().compareTo(a.getValue()))
                .limit(quantidade)
                .map(Map.Entry::getKey)
                .toList();
    }
}
