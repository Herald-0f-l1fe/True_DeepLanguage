#ifndef PARSER
#define PARSER
#include "main.h"
#include "scope.h"


#define cur_tok pars->tokens[pars->pos]
#define next_tok pars->tokens[pars->pos+1]
#define syntax(stat)        \
    if (!(stat))            \
        return NULL;

#define link_node                                   \
    if(pars->tokens[pars->pos]->type != TYPE_LINK)  \
    {                                               \
        printf("NO Link Node\n");                   \
        return NULL;                                \
    }

#define MAX_NUM_PARAM 5

#define is_op_tok(node, operate)                        \
    (node->type == TYPE_OP) && (node->value.op == operate)   

#define MAX_FUNC_NUM 20

struct func_t
{
    char* name;
    char* func_vars[MAX_NUM_PARAM]; 
};

struct ast_tree
{
    node_t** tokens;
    func_t* funcs;
    size_t func_num;
    stack_t* stack;
    size_t pos;

};

node_t* GetFunc         (ast_tree* pars);
node_t* GetProg         (ast_tree* pars);
node_t* GetStat         (ast_tree* pars);
node_t* GetBody         (ast_tree* pars);
node_t* GetIf           (ast_tree* pars);
node_t* GetWhile        (ast_tree* pars);
node_t* GetVarInit      (ast_tree* pars);
node_t* GetVarAct       (ast_tree* pars);
node_t* GetExpres       (ast_tree* pars);
node_t* GetAnd          (ast_tree* pars);
node_t* GetEq           (ast_tree* pars);
node_t* GetComp         (ast_tree* pars);
node_t* GetAddSub       (ast_tree* pars);
node_t* GetMulDiv       (ast_tree* pars);
node_t* GetSign         (ast_tree* pars);
node_t* GetVal          (ast_tree* pars);
node_t* GetBracket      (ast_tree* pars);
node_t* GetPar          (ast_tree* pars);
node_t* GetArgs         (ast_tree* pars);
node_t* GetCall         (ast_tree* pars);
node_t* GetReturn       (ast_tree* pars);



node_t* new_link();

size_t      new_func    (ast_tree* pars, node_t* func_node);
LANG_errors func_check  (ast_tree* pars, char* func_name);

LANG_errors ast_tree_creator(ast_tree* pars, node_t** tokenize, stack_t* stk);
LANG_errors ast_tree_destructor(ast_tree* pars);


#endif