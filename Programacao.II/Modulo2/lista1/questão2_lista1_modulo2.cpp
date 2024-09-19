#include <iostream>
using namespace std;

class Lampada {
public:
    //atributos
    bool ligada;
    int tipo; //incandescente = 1, led = 2 ou fluorecente = 3
    int watt;
    int cor; // amarela = 1, branca = 2 ou outros = 3
    string marca;

    //
    void ligar(){
        ligada = true;
    }

    void desligar(){
        ligada = false;
    }

    bool ehEconomica(){
        if (watt < 40){
            return true;
        } else {
            return false;
        }
    }

    void status(){
        if (ligada){
            cout << "A lampada " << marca << " esta ligada e ";
        } else {
            cout << "A lampada " << marca << " esta deligada e ";
        }

        if (ehEconomica()){
            cout << "eh economica" << endl;
        } else {
            cout << "nao eh economica" << endl;
        }
    }


};

int main (){
    Lampada l1, l2;
    
    //RETIRANDO INFORMAÇÊS DA LAMPADA 1
    cout << "Insira a marca da lampada 1: " << endl;
    cin >> l1.marca;
    cout << "Agora insira sua potencia: " << endl;
    cin >> l1.watt;

    //RETIRANDO INFORMAÇÊS DA LAMPADA 2
    cout << "Insira a marca da lampada 2: " << endl;
    cin >> l2.marca;
    cout << "Agora insira sua potencia: " << endl;
    cin >> l2.watt;


    l1.ligar();
    l2.desligar();

    l1.status();
    l2.status();

}