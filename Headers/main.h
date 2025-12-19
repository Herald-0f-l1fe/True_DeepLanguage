#ifndef FLUX_LIBS
#define FLUX_LIBS
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "../common/COLORS.h"
#define DEBUG
#include "../common/DEBUG.h"
#include <assert.h>


enum lang_type
{
    TYPE_NUM,
    TYPE_OP,
    TYPE_VAR,
    TYPE_LINK,
    TYPE_FUNC
};

enum operate
{
    UNDEF       ,
    IF          ,
    ELSE        ,
    FOR         ,
    WHILE       ,
    RETURN      ,
    DEF         ,
    INIT        ,
    END        ,

    LPAREN      ,
    RPAREN      ,
    LBRACKET    ,
    RBRACKET    ,
    LBRACE      ,
    RBRACE      ,

    COMMA       ,
    SEMICOLON   ,
    COLON       ,

    EQ          ,
    EQEQ        ,
    NEQ         ,
    MORE        ,
    LESS        ,

    ADD         ,
    SUB         , 
    MUL         , 
    DIV         ,
    AND         ,
    OR          
};

union lang_value
{
    double d;
    char* str;
    operate op;
};

struct var_t
{
    char* name;
    double val;
};

struct  node_t
{
    node_t* parent;
    lang_type type;
    lang_value value;
    node_t* left;
    node_t* right;
};


struct  tree_t
{
    int canary_l;
    node_t* root;
    var_t* vars;
    size_t size;
    int canary_r;
};

enum LANG_errors
{
    LANG_OK = 0,
    LANG_ER = 1,
    LANG_CANARY_DIED,
    LANG_NO_VALID_SIZE,
    LANG_NO_ROOT,
};


#define CANARY_L 0xB055
#define CANARY_R 0xDEAD
#define STRSIZE 100



#endif
