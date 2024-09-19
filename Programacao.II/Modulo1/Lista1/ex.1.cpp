// 1.

#include <iostream>

using namespace std;

int main() {

    int a, b;

    cout << "Insira o primeiro valor :\n";
    cin >> a;

    cout << "Insira o segundo valor :\n";
    cin >> b;

    if (a == b) {
        cout << "[ERRO] OS DOIS VALORES SAO IGUAIS";
    }

    if (a > b) {
        cout << a << " eh maior que " << b << endl;
    } else {
        cout << b << " eh maior que " << a << endl;
    }
}

