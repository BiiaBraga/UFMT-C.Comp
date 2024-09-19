package Exemplo5;

public class Vendedor extends Pessoa{

	//instancias
    private float percentualComissao;

    //construtor do vendedor
	public Vendedor(int codigo, String nome, float percentualComissao) {
		super (codigo, nome);
		this.percentualComissao = percentualComissao;
	}

    //getPercentualComissao
	public float getPercentualComissao() {
		return percentualComissao;
	}

    //setPercentualComissao
	public void setPercentualComissao(float percentualComissao) {
		this.percentualComissao = percentualComissao;
	}
    
}
