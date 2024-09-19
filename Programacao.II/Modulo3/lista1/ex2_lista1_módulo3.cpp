#include <iostream>
using namespace std;

//CLASSE DATA
class Data{
private:
    int dia, mes, ano;
public:

//construtor
    Data(int d, int m, int a) : dia(d), mes(m), ano(a) {};

//seletor (get)
    int getDia() {return dia;}
    int getMes() {return mes;}
    int getAno() {return ano;}

//
    int ultimoDiaMes(){
        if (mes==1 || mes==3 || mes==5 || mes==7 || mes==8 || mes==10 || mes==12){
           return 31;

        } 
        
        if (mes==4 || mes==6 || mes==9 || mes==11){  
            return 30;

        } 
        
        if (mes==2){
            if (ano % 4 == 0 && ano % 100 != 0 || ano % 400 == 0) {
            return 29;
            } else {
            return 28;
            }
        }
    }

//metodo para imprimir
    string imprime() {
        cout << dia << "/" << mes << "/" << ano << endl;
    }

//função do operador ==
    friend bool operator==(const Data &lhs, const Data &rhs); 
};



//operador ==
bool operator==(const Data &lhs, const Data &rhs) {
    return lhs.dia == rhs.dia &&
           lhs.mes == rhs.mes &&
           lhs.ano == rhs.ano;
}

bool operator!=(const Data &lhs, const Data &rhs) {
    return !(lhs == rhs);
}



int main(){
    
    Data d1 (31, 12, 2021);
    Data d2 (1, 2, 2020);

    cout << "DATAS INICIAIS: " << endl;
    d1.imprime();
    d1.ultimoDiaMes(); 

    d2.imprime();
    d2.ultimoDiaMes();


//verifica se as datas são iguais
    if (d1==d2){
        cout << "As datas sao iguais" << endl;
    } else {
        cout << "As datas sao diferentes" << endl;
    }
}