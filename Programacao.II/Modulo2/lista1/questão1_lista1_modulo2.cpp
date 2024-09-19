#include <iostream>
using namespace std;


class triangulo {
 
    //DEFINIÇÃO DE ATRIBUTOS (atributos são sempre privados)

public: //posso ser acessado externamente
    float base;
    float altura;

    float calculaArea(){
        return (base*altura)/2;
    }
};

int main(){
    triangulo t1;

    cout << "Insira o valor da base do triangulo: " << endl;
    cin >> t1.base;
    cout << "Insira o valor da altura do triangulo: " << endl;
    cin >> t1.altura;

    cout << "A area eh: " << t1.calculaArea() << endl;
}

