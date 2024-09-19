%{ 
    //AUTOR : Beatriz Braga Silva - 202111722005
    //        Lucas Silva Cardoso dos Santos - 20211122017

    #include <stdio.h>
    #include <stdlib.h> 
    #include <string.h>
    #include "sintatico.tab.h" 
    void yyerror(char *);    

%}

%% 

[a-z]+       { 	printf("[FLEX] VARIAVEL: %s\n",yytext);
                strcpy (yylval.attribute.temp,yytext);
                return VARIABLE;} 
[0-9]+      { 	strcpy (yylval.attribute.temp,yytext);
		        printf("[FLEX] Valor inteiro: %s\n",yytext);
                return INTEGER;} 
[-+()=/*] { 	printf("[FLEX] Operador: %c\n", yytext[0]);
		        return *yytext;} 

[\n]        { printf("\n");}

[ \t]    	; 

.             	yyerror("[FLEX] invalid character"); 

%%

int yywrap(void) { 
    return 1; 
} 
