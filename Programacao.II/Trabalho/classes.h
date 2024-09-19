#ifndef trabalho
#define trabalho
#include <string>
#include <iostream>


using std::cout;
using std::endl;

namespace Trabalho{
//NAMESPACE TRABALHO.........................................................


 //CLASSE TRANSPORTE
    class Transporte{
        private:
            std :: string nome;
            int numPassageiros;
            int velocidadeAtual;

        public:

        //construtor
        Transporte();
        Transporte(std::string nm, int np, int va);
        
        //seletor(get)
        std::string getNome();
        int getNumPassageiros();
        int getVelocidadeAtual();

        //modificadores(set)
        void setNome (std::string name);
        void setNumPassageiros (int numPas);
        void setVelocidadeAtual(int VelAtual);

        //outros métodos
        virtual bool estaParado() = 0;
        friend void operator> (Transporte &lop, Transporte &rop);
           
    };


 //CLASSE AEREO DE TRANSPORTE
    class Aereo : public Transporte{
        private:
            int altura;
        
        public:
        //construtor
        Aereo();
        Aereo(std::string nm, int np, int va, int Altura);

        //seletor(get)
        int getAltura();

        //modificador(set)
        void setAltura(int altura);

        //outros métodos
        virtual void subir(int metros) = 0;
        virtual void descer(int metros) = 0;
        bool estaParado() override;

    };



//CLASSE TERRESTRE DE TRANSPORTE    
    class Terrestre : public Transporte{
        private:

        public:
                
        //construtor
        Terrestre();
        Terrestre(std::string nm, int np, int va);

        //outros métodos
        virtual void frear() = 0;
        bool estaParado() override;
    };




//CLASSE CARRO DE TERRESTRE DE TRANSPORTE
    class Carro : public Terrestre {
        private:
        
        public:

        //construtor
        Carro();
        Carro (std::string nm, int np, int va);;
        
        //outros métodos
        void frear()override;
    };



//CLASSE AVIAO DE AEREO DE TRANSPORTE
    class aviao : public Aereo {

        private:

        public:

        //construtor
        aviao();
        aviao(std::string nm, int np, int va, int Altura);

        //outros métodos
        void subir(int metros) override;
        void descer(int metros) override;
        
    };



//CLASSE BALAO DE AEREO DE TRANSPORTE
    class balao : public Aereo {

        private:

        public:

        //construtor
        balao();
        balao(std::string nm, int np, int va, int Altura);

        //outros métodos
        void subir(int metros) override;
        void descer(int metros) override;
        
    };

}

#endif