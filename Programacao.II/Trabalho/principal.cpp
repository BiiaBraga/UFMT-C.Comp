#include <iostream>
#include <string>
#include "classes.h"

using std::string;
using std::cout;
using std::endl;


//INT MAIN
int main(){

//criação de carro, aviao e balao
Trabalho::Carro c ("Fusca", 5, 50);
Trabalho::aviao a ("militar",90,200,5000);
Trabalho::balao b ("Balaozin",8,20, 500);
    
cout << "TESTANDO CARRO" << endl;
cout << "Nome: " << c.getNome() << endl;
cout << "Numero de Passageiros: " << c.getNumPassageiros() << endl;
cout << "Velocidade Inicial: "<< c.getVelocidadeAtual() << endl;
c.frear();
cout << "Velocidade depois de frear: "<< c.getVelocidadeAtual() << endl << endl;


cout << "======================================" << endl << endl;


cout << "TESTANDO AVIAO" << endl;
cout << "Nome: " << a.getNome() << endl;
cout << "Numero de Passageiros: " << a.getNumPassageiros() << endl;
cout << "Velocidade: " << a.getVelocidadeAtual() << endl;
cout << "Altura inicial: " << a.getAltura() << endl;
a.subir(40);
cout << "Altura depois de subir: " << a.getAltura() << endl;
a.descer(314);
cout << "Altura depois de descer: " << a.getAltura() << endl << endl;


cout << "======================================" << endl << endl;


cout << "TESTANDO BALAO" << endl;
cout << "Nome: " << b.getNome() << endl;
cout << "Numero de Passageiros: " << b.getNumPassageiros() << endl;
cout << "Velocidade: " << b.getVelocidadeAtual() << endl;
cout << "Altura inicial: " << b.getAltura() << endl;
b.subir(40);
cout << "Altura depois de subir: " << b.getAltura() << endl;
b.descer(314);
cout << "Altura depois de descer: " << b.getAltura() << endl << endl;

cout << "======================================" << endl << endl;

cout << "TESTE DA COMPARACAO USANDO FUNCAO AMIGA" << endl;
a > b;

    return 0;

}