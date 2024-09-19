%{ 
	#include <stdlib.h> 
	void yyerror(char *); 
	#include "gramatica.tab.h" 
%} 

%% 

[ \t]		    { }

"o"  		{printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return O;} 

"a"  		{printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return A;} 

"gato"  	{printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return GATO;}

"cachorro"  {printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return CACHORRO;}

"biscoito"  {printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return BISCOITO;}

"comida"  {printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return 	COMIDA;}

"e"  {printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return E;}

"come"  {printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return COME;}

"bonito"  {printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return BONITO;}

"feio"  {printf("yytext: %s\n", yytext);
		 	strcpy( yylval.str, yytext);
		 	return FEIO;}

.        yyerror("invalid character"); 

%% 

int yywrap(void) { 
    return 1; 
}
