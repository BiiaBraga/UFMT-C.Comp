/**
 * @file gen.h
 * @author Beatriz Braga Silva
 * RGA: 202111722005
 *
 * @brief Modulo do gerador de codigo
 * @version 0.4
 * @date 2023-08-23
 * 
 */

#ifndef _GEN_H_
#define _GEN_H_

//bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "struct_compiler.h"
#include "symbols.h"

// Prototipação
void genAdd();
void genSub();
void genMult();
void genDiv();
void genNum(char num_string[MAX_TOKEN]);
void gen_data_section(void);

#endif //_GEN_H_