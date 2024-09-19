/**
 * @file synt.h
 * @author Beatriz Braga Silva
 * RGA: 202111722005
 * @brief Modulo do analisado sintatico
 * @version 0.5
 * @date 2023-09-18
 * 
 */

#ifndef _SYNT_H_
#define _SYNT_H_

//bibliiotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "struct_compiler.h"
#include "lex.h"
#include "gen.h"
#include "symbols.h"

/*
 * Gramatica: 
 *      program -> declarations  statements
 *      declarations -> declaration declarations | [vazio]
 *      declaration -> int id;
 *      statements -> statement statements | [vazio]
 *      statement -> read id; | write id;
 */

// Prototipação
void program (void);
void declarations(void);
void statements (void);
int declaration(void);
int statement(void);

int main();

#endif //_SYNT_H_