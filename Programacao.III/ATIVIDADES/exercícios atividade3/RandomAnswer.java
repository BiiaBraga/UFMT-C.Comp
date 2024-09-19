//GERA 8 RESPOSTAS ALEATÓRIAS, DE ACORDO SE ESTÁ CERTA OU ERRADA
//QUESTÃO 6.36 DO CAP.6

public class RandomAnswer {
    public static void respostasErradas(int respost){
        String[] respostasErradas = {"Não.por favor,tente novamente.","Errado.Tente mais uma vez.","Não desista!","Não.Continue tentando."};
        
        switch(respost){
            case 0:
                System.out.println(respostasErradas[0]);
                break;
            case 1:
                System.out.println(respostasErradas[1]);
                break;
            case 2:
                System.out.println(respostasErradas[2]);
                break;
            case 3:
                System.out.println(respostasErradas[3]);
                break;
            default:
                System.out.println("opção inválida.Tente novamente.");
                break;
        }
    }


    public static void respostasCertas(int respost){
        String[] respostasCertas = {"Muito bom!","Excelente!","Bom trabalho!","Mantenha um bom trabalho!"};

        switch(respost){
            case 0:
                System.out.println(respostasCertas[0]);
                break;
            case 1:
                System.out.println(respostasCertas[1]);
                break;
            case 2:
                System.out.println(respostasCertas[2]);
                break;
            case 3:
                System.out.println(respostasCertas[3]);
                break;
            default:
                System.out.println("opção inválida.Tente novamente.");
                break;
        }
    }
}
