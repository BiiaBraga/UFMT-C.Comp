%{
	#include <string.h>
	#include <stdio.h>
	#include "sintatico.tab.h"
	#include "symbolTable.h"
	void yyerror(char *); 
%}

ws [ \t]
letter [A-Za-z]
digit [0-9]


%%

{ws}           { }

"//".*\n\r  {
	cont_lines++;
}

"//".*\r\n  {
	cont_lines++;
}

"int"	{
	printf("Lexic: int found\n");
	strcpy(yylval.c.str, yytext);
	return INT;
}

{digit}+ {
	strcpy(yylval.c.str, yytext);
	return NUM_INT;
}

"float"	{
	printf("Lexic: float found\n");
	strcpy(yylval.c.str, yytext);
	return FLOAT;
}

{digit}+.{digit}+  {
	strcpy(yylval.c.str, yytext);
	return NUM_FLOAT;
}

"if"	{
	printf("Lexic: if found\n");
	strcpy(yylval.c.str, yytext);
	return IF;
}

"else"	{
	printf("Lexic: else found\n");
	strcpy(yylval.c.str, yytext);
	return ELSE;
}

"while"	{
	printf("Lexic: while found\n");
	strcpy(yylval.c.str, yytext);
	return WHILE;
}

"read"	{
	printf("Lexic: read found\n");
	strcpy(yylval.c.str, yytext);
	return READ;
}

"write"	{
	printf("Lexic: write found\n");
	strcpy(yylval.c.str, yytext);
	return WRITE;
}

"=="	{
	printf("Lexic: == found\n");
	strcpy(yylval.c.str, yytext);
	return EQ;
}

"!="	{
	printf("Lexic: != found\n");
	strcpy(yylval.c.str, yytext);
	return NE;
}

"<="	{
	printf("Lexic: <= found\n");
	strcpy(yylval.c.str, yytext);
	return LE;
}

">="	{
	printf("Lexic: >= found\n");
	strcpy(yylval.c.str, yytext);
	return GE;
}

[-;={}+*()<>/%"] {
	printf("Lexic: %c found\n", *yytext);
	//strcpy(yylval.str, yytext);
	return *yytext;
}

{letter}({letter}|{digit}|_)*	{
	printf("Lexic: id found\n");
	strcpy(yylval.c.str, yytext);
	return ID;
}

\n\r             { cont_lines++; }
\r\n             { cont_lines++; }

. { yyerror("Invalid character"); }

%%

int yywrap (void){
 	return 1;
}
