#include <iostream>
#include <vector>
using namespace std;

//CLASSE VEICULOAVENDA..........................................................................................................................................
class VeiculoAVenda {

private:
    string marca;
    string modelo;
    int ano;
    string cor;
    double precoDeVenda;

public:

    //construtor
    VeiculoAVenda(string marca, string modelo, int ano, string cor, double preco) : marca (marca), modelo (modelo),ano (ano), cor (cor), precoDeVenda (preco) {}

    //seletores (get)
    string getMarca () {return marca;}
    string getModelo () {return modelo;}
    int getAno () {return ano;}
    string getCor () {return cor;}
    double getPreco () {return precoDeVenda;}

    //modificadores(set)
    void setMarca (string m) {marca = m;}
    void setModelo (string mod) {modelo = mod;}
    void setAno (int a) {ano = a;}
    void setCor (string c) {cor = c;}
    void setPreco (double p) {precoDeVenda = p;}

    //outros metodos
    virtual void mostraDados() {
        cout << "Marca: " << marca << endl;
        cout << "Modelo: " << modelo << endl;
        cout << "Ano: " << ano << endl;
        cout << "Cor: " << cor << endl;
        cout.precision(2);
        cout << "Preco do veiculo: " << fixed << precoDeVenda << " reais " << endl;
        
    }
};

//CLASSE AUTOMOVELAVENDA (QUE EH VEICULOAVENDA)...................................................................................................................
class AutomovelAVenda : public VeiculoAVenda {

private:
    float motor;
    bool cambio;
    int portas; 

public:

    //construtor
    AutomovelAVenda (string marca, string modelo, int ano, string cor, double preco, float motor, bool cambio, int portas) : VeiculoAVenda (marca, modelo, ano, cor, preco), motor(motor), cambio(cambio), portas(portas) {} 
    
    float getMotor () {return motor;}
    int getPortas () {return portas;}
    bool getCambio () { return cambio;}

    void setMotor (float mt) {motor = mt;}
    void setCambio (bool cm) {cambio = cm;}
    void setPortas (int pt) {portas = pt;}

    void mostraDados () override {VeiculoAVenda :: mostraDados();
        cout.precision(1);
        cout << "Motor: " << fixed << motor <<endl;
        if (cambio == true) {
            cout << "Cambio: automatico"  << endl;

        }else{
            cout << "Cambio: manual " << endl;
        }
        cout << "Quantidade de Portas: " << portas << endl << endl;
    }
};

//CLASSE MOTOCICLETAAVENDA........................................................................................................................................
class MotocicletaAVenda : public VeiculoAVenda {
private:
    int cilindrada;

public:

    //construtor
    MotocicletaAVenda (string marca, string modelo, int ano, string cor, double preco, int cilindrada) : VeiculoAVenda (marca, modelo, ano, cor, preco), cilindrada(cilindrada) {} 

    //get
    int getCilindrada () {return cilindrada;}

    //set
    void setCilindrada (int cil) {cilindrada = cil;}

    //mostra Dados
    void mostraDados () override {VeiculoAVenda :: mostraDados();
        cout << "Valor da cilindrada: " << cilindrada << endl << endl;
    }
};

//INT MAIN........................................................................................................................................................
int main (){
   
    cout << endl;
    vector <VeiculoAVenda*> v;

    AutomovelAVenda car1 ("Chevrolet", "Onix", 2019, "preto", 52000, 1.0, false, 5 );
    MotocicletaAVenda moto ("Honda", "CG Fan", 2021, "vermelho", 16000, 160 );
    
    double p;

    //cout << "VEICULO: " << endl;
    //car1.mostraDados();

    //cout << "MOTO: " << endl;
    //moto.mostraDados();

    v.push_back(&car1);
    v.push_back(&moto);
    
    for (auto z : v){
        z -> mostraDados();
        p = p + z-> getPreco();
    }
    cout << "O total eh: " << p << endl;
}