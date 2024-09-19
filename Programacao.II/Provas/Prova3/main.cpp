//MAIN
#include <string>
#include <iostream>
#include "PontoCartesiano.h"

using std::string;
using std::cout;
using std::cin;
using std::endl;



int main(){

    PontoCartesiano<int> p1(2,2);

    PontoCartesiano<int> p2(3,3);

    auto p3 = p1 + p2;
    
    p3.imprime(); //(5,5)


    //exibição do erro
    try{
        PontoCartesiano<int> p4(0,0); 
        //p4.imprime();

    } catch (invalid_argument e) {
        cout<< e.what();
    }

}