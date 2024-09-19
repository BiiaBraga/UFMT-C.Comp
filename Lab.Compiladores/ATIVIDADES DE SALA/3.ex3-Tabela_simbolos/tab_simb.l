%{ 
    #include <stdio.h>
    #include <stdlib.h> 
    void yyerror(char *); 
    #include "tab_simb.tab.h" 
%} 

%% 

[a-z]  { 	
    yylval = *yytext - 'a';
	//printf("[FLEX] Variavel: %c - indice %d\n",yytext[0], yylval); 
    return VARIABLE; 
} 

[0-9]+ { 	
    yylval = atoi(yytext);
	//printf("[FLEX] Valor inteiro: %d\n",yylval);
    return INTEGER; 
}

[-+()=/*] { 	
	//printf("[FLEX] Operador: %c\n", yytext[0]);
	return *yytext; } 


[ \t\n]    	; 

.   yyerror("[FLEX - ERROR] Invalid character"); 

%%
 
int yywrap(void) { 
    return 1; 
} 
