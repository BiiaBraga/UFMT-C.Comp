#include <iostream>
#include <vector>
using namespace std;

//CLASSE VEICULOAVENDA..........................................................................................................................................
class Pessoa {

private:
    string nome;
    string cpf;

public:

    //construtor
    Pessoa(string nome,  string cpf) : nome (nome), cpf (cpf) {}

    //seletores (get)
    string getNome () {return nome;}
    string getCpf () {return cpf;}


    //modificadores(set)
    void setNome (string n) {nome = n;}
    void setCpf (string c) {cpf = c;}

    //outros metodos
    virtual void print() {
        cout << "---------------------------" << endl;
        cout << "Nome: " << nome << endl;
        cout << "CPF: " << cpf << endl;
    }
};

//CLASSE AUTOMOVELAVENDA (QUE EH VEICULOAVENDA)...................................................................................................................
class Professor : public Pessoa {

private:
    int siape;

public:

    //construtor
    Professor(string nome, string cpf, int siape) : Pessoa (nome, cpf), siape(siape) {} 
    
    //seletores (get)
    float getSiape () {return siape;}

    //modificadores(set)
    void setSiape (float s) {siape = s;}

    //outros metodos
    void print () override {Pessoa :: print();
        cout << "Categoria: Professor" << endl;
        cout << "SIAPE: " << siape << endl;
        cout << "---------------------------" << endl;
    }
};

//CLASSE MOTOCICLETAAVENDA........................................................................................................................................
class Aluno : public Pessoa {
private:
    int rga;

public:

    //construtor
    Aluno (string nome, string cpf, int rga) : Pessoa (nome, cpf), rga(rga) {}

    //get
    int getRga () {return rga;}

    //set
    void setRga (int r) {rga = r;}

    //mostra Dados
    void print () override {Pessoa :: print();
        cout << "Categoria: Estudante" << endl;
        cout << "RGA: " << rga << endl; 
        cout << "---------------------------" << endl;
    }
};


//INT MIAN ...............................................................................................................................................
int main() {
Pessoa pe("João","12.4356.789-00");
Professor pf1("José","012.234.567-89", 2744102);
Aluno al1("Maria","234.567.890-12", 2020122);
Professor pf2("Antônio","345.567.789-10", 1740120);
Aluno al2("Jorge","456.789.012-34", 2721132);
//30% da nota até aqui
vector<Pessoa*> pp;
pp.push_back(&pe);
pp.push_back(&pf1);
pp.push_back(&al1);
pp.push_back(&pf2);
pp.push_back(&al2);
//+ 30% da nota até aqui
for (auto p : pp){
p->print();
}
//+ 30% da nota até aqui
}