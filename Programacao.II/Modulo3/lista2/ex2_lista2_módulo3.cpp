#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::cin;
using std::endl;

//.........................................................................................................

namespace A {
    namespace B {
        int mult (int x, int y);      
    }
}


int A :: B ::mult (int x, int y){
            int m = x * y;
            cout << m << endl;
            return m;
}


//MAIN....................................................................
int main(){
    namespace AB = A::B;

    cout << "A multiplicacão eh: " << endl;
    AB :: mult (9,9);
}