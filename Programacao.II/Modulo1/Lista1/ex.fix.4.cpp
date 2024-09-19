#include <iostream>
using namespace std;

int fat (int x){
    if (x == 1 || x == 0) {
        return 1;
    }
    return x * fat(x - 1); 
}

int main (){

    int n;

    cout << "Insira um numero: " <<endl;
    cin >> n;

    cout << "O fatorial eh: " << fat (n);
}