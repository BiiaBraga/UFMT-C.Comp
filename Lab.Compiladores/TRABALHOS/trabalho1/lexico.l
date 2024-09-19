%{ 
	#include <stdlib.h> 
	void yyerror(char *); 
	#include "gramatica.tab.h" 
%} 

%% 

[0-9]+  { 
        	yylval = atoi(yytext); 
                return INTEGER; 
        } 

[-+*/()^]  { return *yytext; } 

.|\n /*[ \t\n]   {} /* skip whitespace */

.        yyerror("[FLEX - ERROR] invalid character"); 

%% 

int yywrap(void) { 
    return 1; 
}
