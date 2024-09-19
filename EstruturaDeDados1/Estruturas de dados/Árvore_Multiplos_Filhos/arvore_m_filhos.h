//bibliotecas
#include <stdio.h>
#include <stdlib.h>

//constante
#define T 3

//struct
struct tipo_arv_m_filhos{
    int valores[T];
    int cont;
    struct tipo_arv_m_filhos *filhos[T+1];
};
typedef struct tipo_arv_m_filhos ArvM;

//prototipação
ArvM *alocaNohMFilhos(int);
void insereArvMFilhos(ArvM**, int);
//void percursoOrdemMFilhos(ArvM*);
void percursoPreOrdemMFilhos(ArvM*);
//void percursoPosOrdemMFilhos(ArvM*);
//int qtdValores(ArvM*);
//int alturaArv(ArvM*);
//void imprimeNivel(ArvM*);
//int buscaValor(ArvM*); //retorna 1 se o valor existir e 0 se n
//int buscaMaiorValor(ArvM*);
//int buscaMenorValor(ArvM*);
//int removeArvM(ArvM**, int);
