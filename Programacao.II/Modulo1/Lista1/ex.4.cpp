//4.

#include <iostream>

using namespace std;

bool par (int x){
    if (x % 2 == 0 && x != 0){ 
            return true;
    } else {
            return false;
      }

}

int main () {
    int v[10];
    
    cout << "Insira 10 valores: \n";

    for (int i = 0; i < 10; i++) {       
        cin >> v [i];
    } 
    cout << "Os valores pares sao:" << endl;
    for (auto x : v)
    {
      if (par(x))
      cout << x << endl;  
    
  }
}
