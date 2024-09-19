#include <iostream>
using namespace std;

int main () {

    int N, an, soma;

    cout << "Insira a quantidade de pares: " << endl;
    cin >> N;

    an = (N - 1) * 2;
    soma = (an * N) /2;

    cout << "A soma dos " << N << " pares eh " << soma << endl;

}