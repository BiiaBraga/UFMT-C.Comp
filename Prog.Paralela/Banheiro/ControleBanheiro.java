import java.util.concurrent.Semaphore;
import java.util.Random;

class Banheiro {
    private int pessoasNoBanheiro = 0;
    private char sexoOcupando = 'N'; // 'H' para homens, 'M' para mulheres, 'N' para vazio
    private final int capacidadeMaxima = 3;
    private final Semaphore semaforo = new Semaphore(1);
    private int contadorUso = 0;
    private final int limiteUso = 5; // Grupo é trocado após 5 pessoas
    private char proximoGrupo = 'N'; // Indica qual será o próximo grupo permitido
    private int totalEntraram = 0; // Contador de pessoas que já entraram no banheiro

    public void entrar(char sexo, String nome) throws InterruptedException {
        while (true) {
            semaforo.acquire();

            // Se o banheiro está vazio, define o novo grupo permitido
            if (pessoasNoBanheiro == 0 && sexoOcupando == 'N') {
                sexoOcupando = sexo;
                proximoGrupo = (sexo == 'M') ? 'H' : 'M'; // O próximo grupo será do sexo oposto
            }

            // Impede a entrada do grupo incorreto
            if (sexoOcupando != sexo) {
                semaforo.release();
                Thread.sleep(100); // Aguarda antes de tentar novamente
                continue; // Evita entrar se não for o grupo permitido
            }

            // Permite a entrada apenas do grupo atual e enquanto não atingir o limite de uso
            if (pessoasNoBanheiro < capacidadeMaxima && contadorUso < limiteUso) {
                pessoasNoBanheiro++;
                contadorUso++;
                totalEntraram++; // Incrementa o total de pessoas que entraram
                System.out.println(nome + " entrou no banheiro. Sexo: " + sexo + ". Total: " + pessoasNoBanheiro);
                semaforo.release();
                break;
            }

            semaforo.release();
            Thread.sleep(100); // Aguarda antes de tentar novamente
        }
    }

    public void sair(String nome) throws InterruptedException {
        semaforo.acquire();
        pessoasNoBanheiro--;
        System.out.println(nome + " saiu do banheiro. Restam: " + pessoasNoBanheiro);

        // Se todas as 5 pessoas do grupo usaram e o banheiro está vazio, troca o grupo
        if (pessoasNoBanheiro == 0 && contadorUso == limiteUso && totalEntraram != 100) {
            System.out.println("Troca de grupo no banheiro. Agora é a vez dos " + (proximoGrupo == 'H' ? "homens" : "mulheres") + ".");
            System.out.println(totalEntraram + " pessoas já usaram o banheiro até agora.");

            // Alterna o grupo corretamente
            sexoOcupando = proximoGrupo; // Define o próximo grupo que pode entrar
            contadorUso = 0; // Reseta o contador para o próximo grupo
            proximoGrupo = (proximoGrupo == 'H') ? 'M' : 'H'; // Alterna o grupo para o próximo ciclo
        }

        if (totalEntraram == 100){
            System.out.println("Todas " + totalEntraram + " pessoas já usaram o banheiro até agora.");
        }

        semaforo.release();
    }
}

class Pessoa extends Thread {
    private final Banheiro banheiro;
    private final char sexo;
    private final String nome;
    private final Random random = new Random();

    public Pessoa(Banheiro banheiro, char sexo, String nome) {
        this.banheiro = banheiro;
        this.sexo = sexo;
        this.nome = nome;
    }

    public void run() {
        try {
            banheiro.entrar(sexo, nome);
            Thread.sleep(random.nextInt(3000) + 1000); // Tempo no banheiro
            banheiro.sair(nome);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
    }
}

public class ControleBanheiro {
    public static void main(String[] args) {
        Banheiro banheiro = new Banheiro();

        // Controla o número de homens e mulheres
        int homens = 0;
        int mulheres = 0;

        for (int i = 0; i < 100; i++) {
            char sexo;
            if (homens < 50) {
                sexo = 'H'; // Atribui 'H' para homens até o número de 50
                homens++;
            } else {
                sexo = 'M'; // Depois, atribui 'M' para mulheres até completar 50
                mulheres++;
            }
            new Pessoa(banheiro, sexo, "Pessoa " + (i + 1)).start();
        }
    }
}
