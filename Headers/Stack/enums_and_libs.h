#ifndef ENUMS_AND_LIBS
#define ENUMS_AND_LIBS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
//#define DEBUG
#include "DEBUG.h"
#include "assert.h"



#define PRP(x)                          \
    if (x == nullptr)                   \
        return FAIL;                    \
                                        \

enum commands
{
    PUSH,
    IN,
    ADD,
    SUB,
    MUL,
    DIV,
    SQVRT,
    OUTP,
    HLT, 
    JMP,
    JB,
    JBE,
    JA,
    JAE,
    JE, 
    JNE,
    CALL,
    RET,    
    PUSHM,
    POPM,
    PUSHREG,
    POPREG,
    LABEL,

};

enum error_code
{
    FAIL = -1,
    SUCCESS = 1,
};

#define RETURN_ON_ERROR(func)              \
    if (func == FAIL)                      \
        return FAIL;

enum tips
{
    TYPE_NONE, 
    TYPE_CHAR,
    TYPE_DIGIT,
    TYPE_LABEL,
    TYPE_STR,
};

#endif