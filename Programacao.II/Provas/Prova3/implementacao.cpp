//IMPLEMENTAÇÃ0
#include <string>
#include "PontoCartesiano.h"

using std::string;
using std::cout;
using std::cin;
using std::endl;


//FUNCAO IMPRIME
void imprime(){
    cout << "(" << getX() << "," << getY() << ")" << endl;
}

//OPERADOR +
PontoCartesiano operator+(PontoCartesiano &lop, PontoCartesiano &rop){
    PontoCartesiano test(0,0);
    test.X = lop.X + rop.X;
    test.Y = lop.Y + rop.Y;
    
    return test;
}