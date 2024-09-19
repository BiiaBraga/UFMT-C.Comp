#include "classes.h"


namespace Trabalho{
//FUNCOES de TRANSPORTE..................................................................................................................

//construtor
Transporte::Transporte() = default;
Transporte::Transporte(std::string nm, int np, int va){

    nome = nm;
    numPassageiros = np;
    velocidadeAtual = va;
    
}

//seletor(get)
std::string Transporte :: getNome(){ return nome;}
int Transporte :: getNumPassageiros(){ return numPassageiros;}
int Transporte :: getVelocidadeAtual(){ return velocidadeAtual;}

//modificador(set)
void Transporte :: setNome(std::string name){ nome = name;}
void Transporte :: setNumPassageiros(int numPas){ numPas = numPassageiros;}
void Transporte :: setVelocidadeAtual(int velAtual){ velAtual = velocidadeAtual;}

//operador > para comparação
void operator>(Transporte &lop, Transporte &rop) {
        
    if (lop.getNumPassageiros() > rop.getNumPassageiros()) {
        cout << "O " << lop.getNome() << " tem mais passageiros que " << rop.getNome() <<endl;

    } else if (rop.getNumPassageiros() > lop.getNumPassageiros()) {
        cout << "O " << rop.getNome() << " tem mais passageiros que " << lop.getNome() << endl;

    } else {
        cout <<  "Od dois tem a mesma quantidade de passageiros!" << endl;

    }
}
  



//FUNCOES DE AEREO.......................................................................................................................

//construtor
Aereo::Aereo() = default;
Aereo::Aereo(std::string nm, int np, int va, int Altura) : Transporte(nm, np, va){
    altura = Altura;
}

//seletor (get)
int Aereo :: getAltura(){ return altura;}

//modificador(set)
void Aereo :: setAltura(int alt){altura = alt;}

//funcao esta parada de Aereo
bool Aereo :: estaParado(){
    if (getVelocidadeAtual() == 0){
        cout << "Esta parado" << endl;
        return true;
    } else {
        cout << "Nao esta parado" << endl;
        return false;
    }
}  


//FUNCAO DE BALAO......................................................................................................................

//construtor
balao::balao() = default;
balao::balao(std::string nm, int np, int va, int Altura) : Aereo(nm, np, va, Altura) {}

//funcao subir
void balao :: subir(int metros){;

    int x = getAltura() + metros;

    if (getAltura() < 1000){
        if(x < 1000){
            setAltura(x);
        }else{
            cout << "Nao eh possivel subir mais que 1000 metros!" << endl;
        }
    } else {
        cout << "Nao eh possivel subir mais que 1000 metros!" << endl;
    }
}  

//funcao descer
void balao::descer(int metros) {

    int x = getAltura() - metros;

    if (x == 0 || x < 0) {
        cout << "Não eh possivel descer, pois havera colisao!" << endl;
    } else {
        setAltura(x);
        }
    }


//FUNCAO DE AVIAO...................................................................................................................................

//construtor
aviao::aviao() = default;
aviao::aviao(std::string nm, int np, int va, int Altura) : Aereo(nm, np, va, Altura) {}

//funcao subir    
void aviao :: subir(int metros){;

    int x = getAltura() + metros;

    if (getAltura() < 10000){
        if(x < 10000){
            setAltura(x);
        }else{
            cout << "Nao eh possivel subir mais que 10000 metros!" << endl;
        }
    } else {
        cout << "Nao eh possivel subir mais que 10000 metros!" << endl;
    }
}

//funcao descer
void aviao::descer(int metros) {

    int x = getAltura() - metros;
    
    if (x == 0 || x < 0) {
        cout << "Não eh possivel descer, pois havera colisao!" << endl;
    } else {
        setAltura(x);
    }
}



//FUNCOES DE TERRESTRE.......................................................................................................................

//construtor
Terrestre::Terrestre() = default;
Terrestre::Terrestre(std::string nm, int np, int va) : Transporte(nm, np, va){}

//funcao esta parada de Terrestre
bool Terrestre :: estaParado(){
    if (getVelocidadeAtual() == 0){
        cout << "Esta parado" << endl;
        return true;
    } else {
        cout << "Nao esta parado" << endl;
        return false;
    }
}


//FUNCAO DE CARRO.............................................................................................................................

// construtor
Carro::Carro() = default;
Carro::Carro(std::string nm, int np, int va) : Terrestre(nm, np, va) {}


//funcao freae de carro
void  Carro :: frear(){
    int x = getVelocidadeAtual() - (getVelocidadeAtual() * 0,25);

    if (getVelocidadeAtual() == 0){
        cout << "O carro já esta parado!" << endl;
        } else {
            setVelocidadeAtual(getVelocidadeAtual() - x);
            cout << "A velocidade atual eh " << getVelocidadeAtual() << endl;
        }
}
}
