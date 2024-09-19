//PROTOTIPAÇÃO
#include <string>
#include <iostream>

using std::string;
using std::cout;
using std::cin;
using std::endl;


//NAMESPACE PROVA3
namespace Prova3{

template <typename T, typename U>
//CLASSE PONTO CARTESIANO
    class PontoCartesiano{
        private:
            T Y;
            U X;
        public:

            //construtor
            PontoCartesiano(T pontoY, U pontoX){
                if (pontoY == 0 && pontoX == 0){
                    throw PontoZero ("[ERRO] Nao existe coordenada (0,0)");
                }

            pontoY = Y;
            pontoX = X; 

            }
            
            //get
            T getY() const { return Y;}
            U getX() const { return X;}

            //outros métodos
            void imprime(){}

            // função do operador +
            friend PontoCartesiano operator+(PontoCartesiano &lop, PontoCartesiano &rop);

    };
}

//CLASSE EXCEPTION (PONTO ZERO)
class PontoZero : public std::invalid_argument{
    public:  
        PontoZero (string message) : std::invalid_argument(message){}

};