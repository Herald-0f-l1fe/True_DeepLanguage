#ifndef TOKEN
#define TOKEN

#include "main.h"

struct ops
{
    const char* text;
    operate val;
};

static ops operations[] = 
{
    {"",        UNDEF       },
    {"if",      IF          },
    {"else",    ELSE        },
    {"for",     FOR         },
    {"while",   WHILE       },
    {"return",  RETURN      },
    {"def",     DEF         },
    {"init",    INIT        },
    {"EOF",     END        },
    {"(",       LPAREN      },
    {")",       RPAREN      },
    {"[",       LBRACKET    },
    {"]",       RBRACKET    },
    {"{",       LBRACE      },
    {"}",       RBRACE      },
    {",",       COMMA       },
    {";",       SEMICOLON   },
    {":",       COLON       },
    {"=",       EQ          },
    {"==",      EQEQ        },
    {"!=",      NEQ         },
    {">",       MORE        },
    {"<",       LESS        },
    {"+",       ADD         },
    {"-",       SUB         },
    {"*",       MUL         },
    {"/",       DIV         },
    {"&&",      AND         },
    {"||",      OR,         }
};

static int oper_size = sizeof(operations) / sizeof(ops);

node_t** tokens();
node_t** append_token(node_t*** start, node_t* node);
node_t* get_node(char** str);
operate op_word(char* name);
node_t** tokenize(char** str, size_t* list_size);
void skip_spaces(char** cur_pos);

node_t* getNumber(char** str);
node_t* get_un_op(char** str);
node_t* get_op_func_var(char** str, char* name, int number);


#endif