import org.apache.xmlrpc.WebServer;

public class ServidorFilial {
    public static void main(String[] args) {
        try {
            System.out.println("Iniciando servidor XML-RPC na porta 8080...");
            WebServer server = new WebServer(8080);
            server.addHandler("Monitoramento", new MonitoramentoHandler());
            server.start();
            System.out.println("Servidor pronto!");
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}
