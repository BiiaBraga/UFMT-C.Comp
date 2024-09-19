/**
 * UFMT -- Ciencia da Computacao
 * Compiladores - Prof. Ivairton
 * 
 *Aluna: Beatriz Braga Silva
 *RGA: 202111722005
 *
 * Exemplo 4 - Analisador sintático a partir da TAS
**/

//bibliotecas-----------------------------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Constantes------------------------------------------------------------------------------------------------
#define MAX_CHAR 32
#define true 1
#define false 0
#define ERROR -1

//Regras e simbolos da gramatica-----------------------------------------------------------------------------
#define E   0
#define ER  1
#define T   2
#define TR  3
#define F   4

//Simbolos terminais-----------------------------------------------------------------------------------------
#define id      20
#define sum     21
#define mult    22
#define o_par   23
#define c_par   24
#define end     25
#define empty   11

//Definição de tipos-----------------------------------------------------------------------------------------
//Tipo array int---------------------------------------------
struct arr_int{
    int arr[MAX_CHAR]; 
    int cont;  
    char *lexema[MAX_CHAR];//vetor que guarda o lexema das variaveis
};
typedef struct arr_int typeArrayInt;

//Pilha-----------------------------------------------
struct t_pilha {
    int array[MAX_CHAR];
    int count;
};
typedef struct t_pilha TipoPilha;

//Variaveis globais------------------------------------------------------------------------------------------
char string[MAX_CHAR];
char lookahead;
char *pilha_char[MAX_CHAR];//guarda o lexema das variaveis
int pos;//posição do lookahead
TipoPilha pilha;

//Tabela TAS--------------------------------------------------------------------------------------------------
typeArrayInt TAS[5][6]={
    {{{T,ER},2,"T","E'"},{{ERROR},1,"ERROR"},{{ERROR},1,"ERROR"},{{T,ER},2,"T","E'"},{{ERROR},1,"ERROR"},{{ERROR},1,"ERROR"}},
    {{{ERROR},1,"ERROR"},{{sum,T,ER},3,"sum","T","E'"},{{ERROR},1,"ERROR"},{{ERROR},1,"ERROR"},{{empty},1,"empty"},{{empty},1,"empty"}},
    {{{F,TR},2,"F","T'"},{{ERROR},1,"ERROR"},{{ERROR},1,"ERROR"},{{F,TR},2,"F","T'"},{{ERROR},1,"ERROR"},{{ERROR},1,"ERROR"}},
    {{{ERROR},1,"ERROR"},{{empty},1,"empty"},{{mult,F,TR},3,"mult","F","T'"},{{ERROR},1,"ERROR"},{{empty},1,"empty"},{{empty},1,"empty"}},
    {{{id},1,"id"},{{ERROR},1,"ERROR"},{{ERROR},1,"ERROR"},{{o_par,E,c_par},3,"(","E",")"},{{ERROR},1,"ERROR"},{{ERROR},1,"ERROR"}}
}; 

//Prototipos--------------------------------------------------------------------------------------------------
void empilha(int); //
int desempilha();
int match(int);
void nextToken(); //certo
int digit(); //certo
int isNumber(char); //certo
int verificaLookahead(); //certo
int driver();

//Função que empilha ------------------------------------------------------------------------------------------
void empilha(int valor){
    
    pilha.array[pilha.count] = valor;
    pilha.count++;
    
}

//Função que desempilha----------------------------------------------------------------------------------------
int desempilha() {
    
    printf("Desempilhando: [%s]\n", pilha_char[pilha.count-1]);
    
    pilha.count--;
    pilha_char[pilha.count] = '\0';
    
    return pilha.array[pilha.count];

}

//Verifica o proximo caracter (a frente) na cadeia eh o esperado-----------------------------------------------
int match(int c) {

    int entrada = verificaLookahead();

    if (entrada == c){
        
        if (c == id) {
            digit();
        }

        nextToken();

        return true;
        
    }else if(c == empty){

        return true;
    }
    
    printf("ERROR ---> O caracter não foi reconhecido\n");
    exit(-1);
    
}

/**
 * @brief Funcao que passa ao proximo simbolo da cadeia
 * 
 */
//Funcao que passa ao proximo simbolo da cadeia----------------------------------------------------------------
void nextToken() {
    
    pos++;
    lookahead = string[pos];

}

/**
 * @brief Funcao da regra de derivacao 'digit''
 * 
 * @return int 
 */
//Funcao da regra de derivacao 'digit''------------------------------------------------------------------------
int digit() {
    
    if ( 
        isNumber('0') || isNumber('1') ||
        isNumber('2') || isNumber('3') ||
        isNumber('4') || isNumber('5') ||
        isNumber('6') || isNumber('7') ||
        isNumber('8') || isNumber('9') )
        
    {
        return true;
    }

    return false;
}

/**
 * @brief Verifica se o lookahead eh um id/numero
 * 
 * @param c numero (como char)
 * @return int 
 */
//IS NUMBER----------------------------------------------------------------------------------------------------
int isNumber(char c) {

    if ( lookahead == c ) {
        return true;
    }

    return false;
}

/**
 * @brief Função que verifica o lookahead e retorna o codigo do simbolo terminal
 * 
 * @return int 
 */
//verifica o lookahead-----------------------------------------------------------------------------------------
int verificaLookahead(){
    if (digit())
    {
        return id;
    }else if(lookahead == '+')
    { 
        return sum;
    }else if(lookahead == '*')
    {
        return mult;
    }else if(lookahead == '(')
    {
        return o_par;
    }else if(lookahead == ')')
    {
        return c_par;
    }else if(lookahead == '\0'){
        return end;
    }
    return ERROR;
     
}

//função que faz a Análise sintática dirigida por tabela ------------------------------------------------------
int driver(){

    printf("\nEmpilhando: [$]\n");
    pilha_char[pilha.count] = "$";
    empilha(end);
    printf("Empilhando: [E]\n");
    pilha_char[pilha.count] = "E";
    empilha(E); 

    int a = verificaLookahead();
    int x = 0;

    do {

        x = desempilha();

        if ((x >= 5) || (x == end)) {
            match(x); //Verifica compatibilidade e pega próximo token
            a = verificaLookahead();

        } else if((TAS[x][a-20].arr[0] <= 4) || (TAS[x][a-20].arr[0] >= 0)) {
            
            int c = pilha.count;
            printf("Empilhando: [");

            for (int i = TAS[x][a-20].cont - 1; i >= 0; i--) {
                
                pilha_char[c] = TAS[x][a-20].lexema[i];
                printf("%s,", pilha_char[c]);
                c++;
                empilha(TAS[x][a-20].arr[i]);
            }

            printf("]\n");
            
        } else {
            return false;
        }
        
    } while (x != end);

    printf("\n$--> empty");
    return true;

}

//Funcao principal
int main() {

    pos = 0;
    pilha.count= 0;

    int acept = false;
        
    printf("\nInforme uma cadeia:");
    scanf("%s", string); //leitura da cadeia
    //strcpy(string,"2+3");

    lookahead = string[0];
    acept = driver();

    if (acept) {
        printf("\n\nCadeia PERTENCENTE a linguagem!\n");
    } else {
        printf("\n\nCadeia NAO pertencente a linguagem.\n");
    }

    return 1;
}
