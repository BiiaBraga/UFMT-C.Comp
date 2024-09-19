#include <iostream>
#include <vector>
#include <memory>

using namespace std;

//CLASSE ITEMFATURA.........................................................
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

//OUTROS.......................................................................................................................................................

float ItemFatura :: totalItem(){
    return precoUnit*qtd;
}

void ItemFatura :: imprime(){
    cout << "Id: " << id << endl;
    cout << "nome: " << name << endl;
    cout << "quatidade: " << qtd << endl;
    cout << "preco da unidade: " << precoUnit << endl << endl;

} 

//CLASSE FATURA..................................................................................................................................................

class Fatura {
private:
    vector<ItemFatura> *i;

public:
    Fatura() {i = new vector<ItemFatura>;}
    ~Fatura();

    void addItem(ItemFatura x);
    void totalFatura();
};

//.............................................................................................................................................................

void Fatura :: addItem(ItemFatura x){
    i->push_back(x);
}

void Fatura::totalFatura(){
    float totalSum = 0.0;
    for(auto c : *i){
        c.imprime();
        totalSum = totalSum + c.totalItem();

    }
    cout << endl << "Total da fatura: " << totalSum  << endl << endl << endl;
    
};


//DESTRUIDOR DE FATURA.............................................................................................................................................
Fatura :: ~Fatura() {
    delete i;
}


//MAIN............................................................................................................................................................

int main(){

// Declaração de objetos da classe ItemFatura
    ItemFatura item1 = ItemFatura();
    ItemFatura item2(10101010, "energetico", 3, 10);
    ItemFatura item3(12121212, "chocolate", 7, 10);
    Fatura i;


    i.addItem(item1);
    i.addItem(item2);
    i.addItem(item3);

    i.totalFatura();

}