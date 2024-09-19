package Ex3_16;
import java.util.*;

public class HeartRates {

    //Declaração de instancia-------------------------------------------------------
    private String nome, sobrenome;
    private int dia, mes, ano;

    //Construtor--------------------------------------------------------------------
    public HeartRates (String nome, String sobrenome, int dia, int mes, int ano){
        this.nome = nome;
        this.sobrenome = sobrenome;

        if(dia > 0 && dia <=31){
            this.dia = dia;
        }

        if(mes > 0 && mes <=12){
            this.mes = mes;
        }

        if (ano > 0 && ano <= Calendar.getInstance().get(Calendar.YEAR)){
            this.ano = ano;
        }
    }

    //metodos set--------------------------------------------------------------------
    public void setNome(String nome){ this.nome = nome;}
    public void setSobrenome(String sobrenome){ this.sobrenome = sobrenome;}
    public void setDia(int dia){ this.dia = dia;}
    public void setMes(int mes){ this.mes = mes;}
    public void setAno(int ano){ this.ano = ano;}

    //metodos get--------------------------------------------------------------------
    public String getNome(){return nome;}
    public String getSobrenome(){return sobrenome;}
    public int getDia(){return dia;}
    public int getMes(){return mes;}
    public int getAno(){return ano;}

    //metodo que calcula a idade em anos--------------------------------------------
    public int idade(int ano){
        int anoAtual = Calendar.getInstance().get(Calendar.YEAR);
        int idade = anoAtual - ano;
        return idade;
    }

    //metodo que calcula a frequencia cardiaca maxima-------------------------------
    public int FreqMax (int idade){
        int FreqMax = 220 - idade;
        return FreqMax;
    }

    //metodo que calcula a frequencia cardiaca alvo entre 05 e 0.85-----------------
    public double AlvoBaixo (double FreqMax){
        double AlvoBaixo = FreqMax * 0.5;
        return AlvoBaixo;
    }
    public double AlvoAlto (double FreqMax){
        double AlvoAlto = FreqMax * 0.85;
        return AlvoAlto;
    }


    
}
