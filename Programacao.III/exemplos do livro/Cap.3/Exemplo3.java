// Usando JOptionPane para exibir múltiplas linhas em uma caixa de diálogo.
import javax.swing.JOptionPane;

public class Exemplo3 {
    public static void main(String[] args){

    // pede para o usuário inserir texto 
    String name = JOptionPane.showInputDialog("Qual seu nome?");

    // pede para o usuário inserir texto 
    String resposta = JOptionPane.showInputDialog("Você quer casar comigo?");

    if (resposta.equals("sim") || resposta.equals("Sim")){
        // cria a mensagem
        String message = String.format("Estamos casados então", name);

        // exibe a mensagem para cumprimentar o usuário pelo nomeÿ
        JOptionPane.showMessageDialog(null, message); 

    } else {

        // cria a mensagem
        String message = String.format("Então não fale mais comigo");

        // exibe a mensagem para cumprimentar o usuário pelo nome
        JOptionPane.showMessageDialog(null, message); 
    }

    }

} // fim da classe Exemplo3