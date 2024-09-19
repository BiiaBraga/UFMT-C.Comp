%{ 
    #include <stdio.h>
    #include <stdlib.h>
    int yylex(void); 
    void yyerror(char *); 
%} 

%token INTEGER 
%right '+' '-'
%left '*' '/'

%%

program: 
        program expr       { printf("%d\n", $2); } 
	| 
        ; 
expr:               
	expr '+' term		  { $$ = $1 + $3; printf("++>%d\n", $$);} 
	| expr '-' term           { $$ = $1 - $3; } 
        | term                    { $$ = $1; }
        ; 

term:
        fator                     { $$ = $1; }
        | term '*' fator          { $$ = $1 * $3; printf("**>%d\n", $$); }
        | term '/' fator          { $$ = $1 / $3; }
        ;

fator: 
        INTEGER                   { $$ = $1; printf("-->%d\n", $1); } 
        | '(' expr ')'            { $$ = $2; }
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
