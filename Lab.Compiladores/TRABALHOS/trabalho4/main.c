//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern FILE *yyin;

//main
int main(int argc, char const *argv[]){

    if(argc == 2){
	    yyin = fopen(argv[1], "r");

        if(yyin != NULL){
            int ret = yyparse(); // chamada do analisador sintatico
            return ret;  
        } else {
                printf("[ERRO] Nao foi possivel abri o arquivo %s!\n", argv[1]);
                return 1;
        }

    } else {
        printf("[ATENCAO]Para executar o compilador eh necessario informar o nome do arquivo de entrada\n");
        return 1;
    }

}



