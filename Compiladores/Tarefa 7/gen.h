/**
 * @file gen.h
 * @author Beatriz Braga Silva
 * RGA: 202111722005
 * @brief Modulo do gerador de codigo
 * @version 0.4
 * @date 2023-09-18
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

// Prototipos
void genAdd();
void genSub();
void genMult();
void genDiv();
void genNum(char num_string[MAX_TOKEN]);
void gen_preambule(void);
void gen_data_section(void);
void gen_preambule_code(void);
void gen_epilog_code(void);
void gen_read(char*, int);
void gen_write(char*, int);

#endif //_GEN_H_