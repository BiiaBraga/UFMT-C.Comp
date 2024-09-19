#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::cin;
using std::endl;

//.........................................................................................................

namespace X {
    void soma(int x, int y){
        int som1 = x + y;
        cout << som1 << endl;
    }
}

namespace Y {
    soma(int x, int y){
        int som2 = x + y;
        cout << som2 << endl;

    }
}

int main(){
    int a = 1;
    int b = 2;
    int c = 3;
    int d = 4;

    cout << "A primeira soma eh: " << endl;
    X::soma (a,b);

    cout << "A segunda soma eh: " << endl;
    Y::soma (c,d);

}

