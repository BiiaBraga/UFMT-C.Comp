import org.apache.xmlrpc.XmlRpcClient;
import java.util.*;

public class ClienteMonitoramento {
    public static void main(String[] args) {
        try {
            XmlRpcClient client = new XmlRpcClient("http://localhost:8080/");

            String filialA = "FilialA";
            String filialB = "FilialB";

            // Chama obterTotalVendasDiarias
            Vector<Object> paramsA = new Vector<>();
            paramsA.add(filialA);
            Double totalA = (Double) client.execute("Monitoramento.obterTotalVendasDiarias", paramsA);

            // Chama listarProdutosMaisVendidos
            Vector<Object> paramsA2 = new Vector<>();
            paramsA2.add(filialA);
            paramsA2.add(2);
            Object[] topA = (Object[]) client.execute("Monitoramento.listarProdutosMaisVendidos", paramsA2);

            System.out.println("Vendas totais da " + filialA + ": R$ " + totalA);
            System.out.println("Produtos mais vendidos da " + filialA + ": " + Arrays.toString(topA));

            // Agora para a FilialB
            Vector<Object> paramsB = new Vector<>();
            paramsB.add(filialB);
            Double totalB = (Double) client.execute("Monitoramento.obterTotalVendasDiarias", paramsB);

            Vector<Object> paramsB2 = new Vector<>();
            paramsB2.add(filialB);
            paramsB2.add(2);
            Object[] topB = (Object[]) client.execute("Monitoramento.listarProdutosMaisVendidos", paramsB2);

            System.out.println("Vendas totais da " + filialB + ": R$ " + totalB);
            System.out.println("Produtos mais vendidos da " + filialB + ": " + Arrays.toString(topB));

        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}
