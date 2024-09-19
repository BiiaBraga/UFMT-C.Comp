#include <iostream>
#include <string>

using namespace std;

//CLASSE HOUR EXCEPTION
class HourException : public std::out_of_range{
    public:  
        HourException (string message) : std::out_of_range(message){}

};



//CLASSE MINUTES EXCEPTION
class MinutesException : public std::out_of_range{
    public:  
        MinutesException (string message) : std::out_of_range(message){}

};



//CLASSE SECONDS EXCEPTION
class SecondsException : public std::out_of_range{
    public:  
        SecondsException (string message) : std::out_of_range(message){}

};


//CLASSE OUT OF RANGE
class tempo{
    private:
        int h;
        int m;
        int s;

    public:

        //construtor
        tempo(int horas, int minutos, int segundos) {
            if (horas > 23 || horas < 0){
                throw HourException ("horas deve estar entre 0 e 23");
            }

            if (minutos < 0 || minutos > 59){
                throw MinutesException ("minutos deve estar entre 0 e 59");
            }

            if (segundos < 0 || segundos > 59){
                throw SecondsException ("segundos deve estar entre 0 e 59");
            }

            h = horas; 
            m = minutos;
            s = segundos;

        } 

        //seletor(get)
        int getHoras(){return h;}
        int getMinutos(){return m;}
        int getSegundos(){return s;}

        //modificador(set)
        // void setHoras(int horas) { horas = horas;}
        // void setMinutos(int minutos) { minutos = minutos;}
        // void setSegundos(int segundos) { segundos = segundos;}

        //outros métodos
        void imprime(){
            cout << "O horario eh: " << getHoras() << " : " << getMinutos() << " : " << getSegundos() <<endl;
        }
   
};







//INT MAIN
int main(){

    try{
        tempo t1 (23,30,30); 
        t1.imprime();
    } catch (out_of_range e){
        cout<< e.what();
    }
}




