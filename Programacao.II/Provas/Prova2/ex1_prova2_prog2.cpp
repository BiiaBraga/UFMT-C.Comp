#include <iostream>
#include <vector>
#include <memory>
using namespace std;

//CLASSES............................................................................................
class Compra {

private: 
    double valor;
    string local;
    int parcela;
    vector<int> data;
    vector<int> hora;

public:

//contrutor
    Compra() = default;
    Compra (double valor, string local, int parcela, vector<int> data, vector<int> hora ) : valor(valor), local(local), parcela(parcela), data (data), hora(hora) {}

//seletor
    double getValor () {return valor;}
    string getLocal () {return local;}
    int getParcela () {return parcela;}
    vector <int> getData () {return data;}
    vector <int> getHora() {return hora;}

//modificador
    void setValor (double v) {valor = v;}
    void setLocal (string l) {local = l;}
    void setParcela (int p) {parcela = p;}
    void setData (vector <int> d) {data = d;}
    void setHora (vector <int> h) {hora = h;}

//outros metodos
    void print () {
        cout << "Compra Realizada " << endl;
        cout << "Data-Hora: " << data << " - " << hora << endl;
        cout << "Local: " << local << endl;
        cout << "Valor: " << parcela << "x R$" << valor<< endl;
    }

/*
   class FaturaCartao {
private:
    vector<Compra> *i;

public:
    FaturaCartao() {i = new vector<Compra>;}
    ~FaturaCartao();

    void add(Compra x){
        i->push_back(x);
    }

    void fechaFatura(){
        float totalSum = 0.0;
    for(auto c : *i){
        c.print();
        totalSum = totalSum + c.fechaFatura();

    }

    cout << "||   Fatura Fechada   ||" << endl;
    cout << data << "|" << "R$ " << valor << "|" << local << endl;
    cout << "Total Fatura: R$" << totalSum << endl;
    };
};

//DESTRUIDOR DE FATURA.............................................................................................................................................
FaturaCartao :: ~FaturaCartao() {
    delete i;
}

*/ 
};


//INT MAIN...........................................................................................
int main() {

    Compra c1;
    Compra c2(100, "Restaurante", 1, 22, 10, 2022, 12, 57);

    c1.print();
    c2.print();

//20% da nota até aqui
    c1.setLocal("Oficina");
    c1.setValor(600.0);
    c1.setParcela(3);
    c1.setData(23,10,2022);
    c1.setHora(15,45);
    c1.print();

//+ 40% da nota até aqui
 /*   FaturaCartao f;

    f.add(c1);
    f.add(c2);
    Compra c3(700,"Loja",2,24,10,2022,11,32);

    f.add(c3);
    f.fechaFatura();
*/
//+ 40% da nota até aqui
}