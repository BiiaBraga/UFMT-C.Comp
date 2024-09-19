#include <iostream>
using namespace std;

class empregado{
public:

    //atributos
    string name;
    float salario;

    
    void mostraDados (){
        cout << "O funcionario " << name << " recebe " << salario << endl;
    }

    float aumento (float porcentagem){
        salario = salario + (salario*porcentagem);
    }

   
};


int main(){
    empregado funcionario1;
    float porcentagem;

    cout << "Insira o nome do funcionario: " << endl; 
    cin >> funcionario1.name;

    cout << "Insira seu salario: " << endl;
    cin >> funcionario1.salario;

    cout << "Insira a porcentagem de seu aumento entre 0 e 1: " << endl;
    cin >> porcentagem;


    cout << "ANTES: " << endl;
    funcionario1.mostraDados();

    funcionario1.aumento(porcentagem);

    cout << "DEPOIS: " << endl;
    funcionario1.mostraDados();

}