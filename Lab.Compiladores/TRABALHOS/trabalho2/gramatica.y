%{  
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    int yylex(void); 
    void yyerror(char *); 
%} 

%union {
        char str[64];
};

%type <str> oracao artigo substantivo sujeito verbo complemento predicado
%token <str> O A GATO CACHORRO COMIDA BISCOITO E COME BONITO FEIO

%%

oracao: 
        sujeito predicado       {strcpy($$,$1);
                                 strcat($$," ");
                                 strcat($$, $2);
                                 printf("ORACAO: %s\n", $$);}      
        ;

sujeito: 
        artigo substantivo      {strcpy($$,$1);
                                 strcat($$," ");
                                 strcat($$, $2);
                                 printf("SUJEITO: %s\n", $$);}
        ;                
                          
artigo: 
        O                       {strcpy($$,$1);   printf("ARTIGO: %s\n",$$);}
      	| A                     {strcpy($$,$1);   printf("ARTIGO: %s\n",$$);}
        ;
        
substantivo: 
        GATO                    {strcpy($$,$1);  printf("SUBSTANTIVO: %s\n",$$);}
      	| CACHORRO              {strcpy($$,$1);  printf("SUBSTANTIVO: %s\n",$$);}
      	| COMIDA                {strcpy($$,$1);  printf("SUBSTANTIVO: %s\n",$$);}
        | BISCOITO              {strcpy($$,$1);  printf("SUBSTANTIVO: %s\n",$$);}
      	;

predicado: verbo complemento    {strcpy($$,$1);
                                 strcat($$," ");
                                 strcat($$, $2);
                                 printf("PREDICADO: %s\n\n", $$);}
            ;

verbo:  E                       {strcpy($$,$1);  printf("VERBO: %s\n",$$);}
        | COME                  {strcpy($$,$1);  printf("VERBO: %s\n",$$);}
        ;
        
complemento: 
        BONITO                  {strcpy($$,$1);  printf("COMPLEMENTO: %s\n",$$);}
        | FEIO                  {strcpy($$,$1);  printf("COMPLEMENTO: %s\n",$$);}
        |substantivo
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
