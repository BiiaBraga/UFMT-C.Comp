package Exemplo2;

public class Vendedor {

    //instancias
    private int codigo;
	private String nome;
	private float percentualComissao;
	
    //construtor de vendedor
	public Vendedor (int codigo, String nome, float percentualComissao) {
		this.codigo = codigo;
		this.nome = nome;
		this.percentualComissao = percentualComissao;
	}

    //getCodigo
	public int getCodigo() {
		return codigo;
	}

    //setCodigo
	public void setCodigo(int codigo) {
		this.codigo = codigo;
	}

    //getNome
	public String getNome() {
		return nome;
	}

    //setNome
	public void setNome(String nome) {
		this.nome = nome;
	}

    //getPorcentualComissao
	public float getPercentualComissao() {
		return percentualComissao;
	}

    //setPorcentualComissao
	public void setPercentualComissao(float percentualComissao) {
		this.percentualComissao = percentualComissao;
	}
    
}
