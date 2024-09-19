#include <iostream>
using namespace std;

// CLASSE DATA
class Data
{
private:
    int dia, mes, ano;

public:
    // construtor
    Data(int d, int m, int a) : dia(d), mes(m), ano(a){};

    // seletor (get)
    int getDia() { return dia; }
    int getMes() { return mes; }
    int getAno() { return ano; }

    // set

    // metodo para o ultimo dia do mes
    int ultimoDiaMes()
    {
        if (mes == 1 || mes == 3 || mes == 5 || mes == 7 || mes == 8 || mes == 10 || mes == 12)
        {
            return 31;
        }

        if (mes == 4 || mes == 6 || mes == 9 || mes == 11)
        {
            return 30;
        }

        if (mes == 2)
        {
            if (ano % 4 == 0 && ano % 100 != 0 || ano % 400 == 0)
            {
                return 29;
            }
            else
            {
                return 28;
            }
        }
    }

    // metodo para imprimir
    void imprime()
    {
        cout << dia << "/" << mes << "/" << ano << endl;
       //return to_string(dia) + "/" + to_string(mes) + "/" + to_string(ano);
    }

    // função do operador ==
    friend bool operator==(const Data &lhs, const Data &rhs);
    // função do operador ++
    friend int operator++(Data &lop);
    // função do operador +
    friend Data operator+(Data &lop, int rop);
    // função do operador +=
    friend void operator+=(Data &lop, int rop);
    // função do operador >>
    friend std::istream &operator>>(std::istream &is, Data &p);
    // função do operador <<
    friend std::ostream &operator<<(std::ostream &os,const Data &p);
};

//...................................................................................................................................................................
// operador ==
bool operator==(const Data &lhs, const Data &rhs)
{
    return lhs.dia == rhs.dia &&
           lhs.mes == rhs.mes &&
           lhs.ano == rhs.ano;
}

bool operator!=(const Data &lhs, const Data &rhs)
{
    return !(lhs == rhs);
}

// operador ++
int operator++(Data &lop)
{

    if (lop.dia < lop.ultimoDiaMes())
    {
        return lop.dia++;
    }
    else if (lop.dia+1 > lop.ultimoDiaMes())
    {
        lop.dia = 1;
        lop.mes++;
        if (lop.mes >= 12)
        {
            lop.mes = 1;
            return lop.ano++;
        }
        return lop.mes;
    }
}

// operador +
Data operator+(Data &lop, int rop)
{
    Data d(0, 0, 0);
    d.dia = lop.dia + rop;
    d.mes = lop.mes;
    d.ano = lop.ano;

    while (d.dia > lop.ultimoDiaMes()){
    if (d.dia > lop.ultimoDiaMes())
    {
        d.mes = lop.mes + 1;
        d.dia = (d.dia - lop.ultimoDiaMes());
    }

    if (d.mes > 12)
    {
        d.ano = lop.ano + 1;
        d.mes = 1;
    }
    }
    return d;
}

// operador +=
void operator+=(Data &lop, int rop)
{
    operator+(lop, rop);
}

//operador >>
std::istream &operator>>(std::istream &is, Data &p){
    cout << "Digite uma data xx/xx/xxxx"<< endl;
    is >> p.dia >> p.mes>> p.ano;
    if(is){

    }
    return is;

}

//operador <<
std::ostream &operator<<(std::ostream &os,const Data &p){
    os << p.dia << "/" << p.mes << "/" << p.ano;
    return os;
}

//INT MAIN..................................................................................................
int main()
{

    Data d1(31, 12, 2021);
    Data d2(29, 2, 2020);

    cout << "DATAS INICIAIS: " << endl;
    d1.imprime();
    d1.ultimoDiaMes();

    d2.imprime();
    d2.ultimoDiaMes();

    // verifica se as datas sao iguais
    if (d1 == d2)
    {
        cout << "As datas sao iguais" << endl;
    }
    else
    {
        cout << "As datas sao diferentes" << endl;
    }

    cout << endl
         << endl;

    // incrementa um dia as datas

    cout << "VALORES APOS INCREMENTO DE UM DIA:" << endl;
    ++d1;
   d1.imprime();
    ++d2;
    d2.imprime();

cout << endl << endl;
    // soma das datas

    cout << "A SOMA DAS DATAS EH: " << endl;
    Data d3 = d1 + 2;
    cout << d3.getDia() << "/" << d3.getMes() << "/" << d3.getAno() << endl << endl << endl;    

    // Sobrecarga operador +=
       for (int i = 0; i < 10; i++)
    {
        d2 += 1;
        
    }
        
    cout << "O NOVO VALOR DE D2:" << endl;
    d2.imprime();

    cout << endl << endl;

    //verifica a entrada e saida20
    cin >>  d1;
    cout << d1;
}