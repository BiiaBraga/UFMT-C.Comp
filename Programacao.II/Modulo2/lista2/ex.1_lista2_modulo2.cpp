#include <iostream>

using namespace std;


class ItemFatura {
private:
    int id;
    string name;
    int qtd;
    float precoUnit;

public:  
// construtor
ItemFatura() = default;
ItemFatura(int i, string nm, int q, float pu) : id(i), name(nm), qtd(q), precoUnit (pu){}

//seletores (get)
int getId ();
string getName ();
int getQtd();
float getPrecoUnit();


//modificadores(set)
void setId (int);
void setName (string);
void setQtd (int);
void setPrecoUnit (float);

//outros métodos
float totalItem();
void imprime();
};

//GET.......................................................................................

int ItemFatura :: getId(){
    return id;
}

string ItemFatura :: getName(){
    return name;
}

int ItemFatura :: getQtd(){
    return qtd;
}

float ItemFatura :: getPrecoUnit(){
    return precoUnit;
}

//SET...........................................................................................

void ItemFatura :: setId(int i){
    id = i;
}

void ItemFatura :: setName(string nm){
    name = nm;
}

void ItemFatura :: setQtd(int q){
    qtd = q;
}

void ItemFatura :: setPrecoUnit(float pu){
    precoUnit = pu;
}

//OUTROS......................................................................................

float ItemFatura :: totalItem(){
    return precoUnit*qtd;
}

void ItemFatura :: imprime(){
    cout << "Id: " << id << endl;
    cout << "nome: " << name << endl;
    cout << "quatidade: " << qtd << endl;
    cout << "preco da unidade: " << precoUnit << endl;
} 

//MAIN......................................................................................

int main(){

    ItemFatura p1 = ItemFatura();
    ItemFatura p2 (10101010, "energetico", 3, 10);

    cout << "PRODUTO 1" << endl;
    cout << "ANTES: " << endl;
    p1.imprime();
    p1.setId(12121212);
    p1.setName("chocolate");
    p1.setPrecoUnit(7);
    p1.setQtd(10);
    cout << " " << endl;
    cout << "DEPOIS: " << endl;
    p1.imprime();
    cout << "O total eh: "<< p1.totalItem() << endl;

    cout << "......................................................................." << endl;

    cout << "PRODUTO 2" << endl;
    cout << "ANTES: " << endl;
    p2.imprime();
    cout << "O total era: "<< p2.totalItem() << endl << endl;
    p2.setPrecoUnit(5);
    //cout << " " << endl;
    cout << "DEPOIS: " << endl;
    p2.imprime();
    cout << "O total eh: "<< p2.totalItem() << endl;

}
