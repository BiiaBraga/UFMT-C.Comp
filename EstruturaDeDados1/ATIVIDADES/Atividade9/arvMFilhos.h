#ifndef __ARVMFILHOS__   //verifica se modulo jah foi definido
#define __ARVMFILHOS__   //define nome de modulo

//bibliotecas
#include <stdlib.h>
#include <stdio.h>

//constante
#define T 3 

//struct
struct tipo_arv_m_filhos{ // declaracao da estrutura
    int valores[T];
    int cont;
    struct tipo_arv_m_filhos *filhos[T+1];
};
typedef struct tipo_arv_m_filhos ArvM;

// prototipacao 
ArvM *alocaNohMFilhos(int);
void insereArvM(ArvM**, int);
void percursoPreOrdemMFilhos(ArvM*);
int alturaArvN(ArvM*);

int **read_file(const char*, int*, int*); 
void insere_arv_line_col(int**, ArvM**, ArvM**, int, int); 
void print_matriz(int**, int, int);

#endif