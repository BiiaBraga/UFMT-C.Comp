#include <iostream>
using namespace std;

int main (){

    int n;

    cout << "Insira a quantidade de numeros: " << endl;
    cin >> n;

    cout << "Os " << n << " primeiros numeros ao quadrado sao: " << endl;

    for (int i=1; i<=n; i++){
        cout << i*i << endl;
    }
}