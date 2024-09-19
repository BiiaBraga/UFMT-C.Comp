//2.

#include <iostream>

using namespace std;

int main (){
    int a,b;

    cout << "Insira um valor para Fahrenheit: \n";
    cin >> a;

    b = (a - 32) * 5/9; 

    cout << "O quivalente de " << a << " em Celsius eh " << b << endl;
}
