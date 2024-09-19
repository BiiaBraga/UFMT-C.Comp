%{ 
    #include <stdio.h>
    #include <stdlib.h>
    int yylex(void); 
    void yyerror(char *); 
%} 

%token INTEGER 
%left '+' '-'

%%

program: 
        program expr '\n'       { printf("%d\n", $2); } 
	|  
        ; 
expr: 
        INTEGER                 { $$ = $1; } 
	| expr '+' expr		{ $$ = $1 + $3; } 
	| expr '-' expr         { $$ = $1 - $3; } 
        ; 

%% 

void yyerror(char *s) { 
    printf( "%s\n", s); 
} 

int main(int argc, char *argcv[]) { 

    if(argc == 2){
        FILE *input_file;
        input_file = fopen(argcv[1], "r");
        if(input_file != NULL){
                stdin = input_file;
                yyparse(); 
                return 0;
        } else {
                printf("[ERRO] Nao foi possivel abri o arquivo %s!\n", argcv[1]);
                return 1;
        }

    } else {
        printf("[ATENCAO]Para executar o compilador eh necessario informar o nome do arquivo de entrada\n");
        printf("Exemplo: %s codigo.c\n", argcv[0]);
        return 1;
    }

} 
