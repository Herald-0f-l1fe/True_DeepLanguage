#include "parser.h"


LANG_errors ast_tree_creator(ast_tree* pars, node_t** tokenize, stack_t* stk)
{
    pars->pos = 0;
    pars->tokens = tokenize;
    pars->func_num = 0;
    pars->funcs = (func_t*) calloc(MAX_FUNC_NUM, sizeof(func_t));   
    stack_creator(stk, 20);
    pars->stack = stk;
    new_scope(pars->stack);
    stack_dump(pars->stack, __FILE__, __LINE__, __FUNCTION__);
    return LANG_OK;
}

LANG_errors ast_tree_destructor(ast_tree* pars)
{
    stack_destructor(pars->stack);
    free(pars->funcs);
    return LANG_OK;
}


node_t* GetProg(ast_tree* pars)
{
    node_t* node = NULL;
    node_t* root = NULL;
    node_t* old = NULL;

    while (!(cur_tok->type == TYPE_OP && cur_tok->value.op == END))
    {
        if (cur_tok->type == TYPE_OP && cur_tok->value.op == DEF)
        {
            node = GetFunc(pars);
            printf(YELLOW "GetFunc in GetProg = %p\n" RESET, node);
        }

        else
        {
            node = GetStat(pars);
            printf(YELLOW "GetStat in GetProg= %p\n" RESET, node);
        }

        if (node == NULL)
            return NULL;

        if (old != NULL)
            old->right = node;
        else 
            root = node;
        
        old = node;
    }
    return root;
}

node_t* GetFunc(ast_tree* pars)
{
    node_t* op_def = cur_tok;
    printf(BLUE "op_def = %p" RESET, op_def);
    pars->pos++;
    node_t* first_link = new_link();
    node_t* second_link = new_link();

    syntax(cur_tok->type == TYPE_FUNC)
    node_t* func_name = cur_tok;
    syntax(new_func(pars, func_name))
    pars->pos++;
    syntax(is_op_tok(cur_tok, LPAREN))
    pars->pos++;

    
    new_scope(pars->stack);

    node_t* params = GetPar(pars);
    printf(YELLOW "GetPar in GetFunc = %p\n" RESET, params);
    node_t* body = GetBody(pars);
    printf(YELLOW "GetBody in GetFunc = %p\n" RESET, body);
    delete_scope(pars->stack);
    
    op_def->left = first_link;
    first_link->right = second_link;
    first_link->left = func_name;
    second_link->left = params;
    second_link->right = body;

    return op_def;
}

size_t new_func(ast_tree* pars, node_t* func_node)
{
    for (size_t i = 0; i < pars->func_num; i++)
    {
        if (!strcmp(pars->funcs[i].name, func_node->value.str))
        {
            printf(RED "SYNTAX ERROR, FUNC %s already was\n" RESET, func_node->value.str); 
            return 0;
        }
    }
    pars->funcs[pars->func_num].name = func_node->value.str;
    pars->func_num++;    
    return 1;
}


node_t* GetStat(ast_tree* pars)
{
    node_t* root = NULL;

    if (is_op_tok(cur_tok, IF))
    {
        root = GetIf(pars);
        printf(YELLOW "GetIF in GetStat = %p\n" RESET, root);
        
    }
    else if (is_op_tok(cur_tok, WHILE))
    {
        root = GetWhile(pars);
        printf(YELLOW "GetWhile in GetStat = %p\n" RESET, root);
    }
    else if (is_op_tok(cur_tok, RETURN))
    {
        root = GetReturn(pars);
        printf(YELLOW "GetReturn in GetStat = %p\n" RESET, root);
    }
    else if (is_op_tok(cur_tok, INIT))
    {
        root = GetVarInit(pars);
        printf(YELLOW "GetVarInit in GetStat = %p\n" RESET, root);
    }
    else if (cur_tok->type == TYPE_FUNC)
    {
        root = GetCall(pars);
        syntax(cur_tok->type == TYPE_OP && cur_tok->value.op == SEMICOLON)
        node_t* semicolon = cur_tok;

        semicolon->left = root;
        root = semicolon;
        pars->pos++;
    }

    else if (cur_tok->type == TYPE_VAR) 
    {
        root = GetVarAct(pars);
        printf(YELLOW "GetVarAct in GetStat = %p\n" RESET, root);
    }
 
    else
    {
        root = GetExpres(pars);
        printf(YELLOW "GetExpres in GetStat = %p\n" RESET, root);
        syntax(is_op_tok(cur_tok, SEMICOLON))
        node_t* semicolon = cur_tok;
        semicolon->left = root;
        root = semicolon;
        pars->pos++;
    }
    return root;
}

node_t* GetBody(ast_tree* pars)
{

    syntax(is_op_tok(cur_tok, LBRACE))
    printf("IS LBRACE\n");
    pars->pos++;
    
    node_t* old = NULL;
    node_t* root = NULL;
    node_t* node = NULL;

    new_scope(pars->stack);
    while(!(is_op_tok(cur_tok, RBRACE)))
    {
        printf("start while\n");
        node = GetStat(pars);
        printf(YELLOW "GetStat in GetBody = %p\n" RESET, node);
        if (node == NULL)
        {
            delete_scope(pars->stack);
            return NULL;
        }

        if (old != NULL)
            old->right = node;
        else    
            root = node;

        old = node;
    }
    syntax(is_op_tok(cur_tok, RBRACE))
    pars->pos++;
    delete_scope(pars->stack);

    return root;
}

node_t* GetIf(ast_tree* pars)
{
    node_t* else_node = NULL;
    node_t* else_body = NULL;
    
    syntax(is_op_tok(cur_tok, IF))


    node_t* root = cur_tok;

    pars->pos++;
    syntax(is_op_tok(cur_tok, LPAREN))
    pars->pos++;
    node_t* cond = GetExpres(pars);
    printf(YELLOW "GetExpres in GetIf = %p\n" RESET, cond);
    syntax(is_op_tok(cur_tok, RPAREN))
    pars->pos++;
    root->left = cond;
    node_t* body = GetBody(pars);
    printf(YELLOW "GetBody in GetIf = %p\n" RESET, body);
    if (is_op_tok(cur_tok, ELSE))
    {
        else_node = cur_tok;
        pars->pos++;
        else_body = GetBody(pars);
    }
    if (else_body != NULL)
    {
        root->right = else_node;
        else_node->left = body;
        else_node->left = body;
        else_node->right = else_body;
    }

    else
        root->right = body;

    node_t* link = new_link();
    link->left = root;

    return link;
}

node_t* GetWhile(ast_tree* pars)    
{
    node_t* root = cur_tok;
    pars->pos++;

    syntax(is_op_tok(cur_tok, LPAREN))
    pars->pos++;
    node_t* cond = GetExpres(pars);
    printf(YELLOW "GetExpres in GetWhile = %p\n" RESET, cond);
    syntax(is_op_tok(cur_tok, RPAREN))
    pars->pos++;
    
    node_t* body = GetBody(pars);
    printf(YELLOW "GetBody in GetWhile = %p\n" RESET, body);
    root->left = cond;
    root->right = body;

    node_t* link = new_link();
    link->left = root;
    return link;

}

node_t* GetVarInit(ast_tree* pars)
{
    node_t* init = cur_tok;
    pars->pos++;
    syntax(cur_tok->type == TYPE_VAR)
    node_t* var = cur_tok;
    var_init(pars->stack, var->value.str);
    pars->pos++;
    syntax(is_op_tok(cur_tok, EQ))
    node_t* eq = cur_tok;
    pars->pos++;
    node_t* expr = GetExpres(pars);
    printf(YELLOW "GetExpres in GetVarInit = %p\n" RESET, expr);
    syntax(is_op_tok(cur_tok, SEMICOLON))
    node_t* link = cur_tok;             
    pars->pos++;

    eq->left = var;
    eq->right = expr;

    link->left = eq;
    init->left = link;
    return init;
}

node_t* GetVarAct(ast_tree* pars)
{
    node_t* var = cur_tok;
    pars->pos++;
    if (var_every(pars->stack, var->value.str) == LANG_OK)
    {
        syntax(is_op_tok(cur_tok, EQ))
        node_t* eq = cur_tok;
        pars->pos++;

        node_t* value = GetExpres(pars);
        printf(YELLOW "GetExpres in GetVarAct = %p\n" RESET, value);
        //syntax(is_op_tok(cur_tok, SEMICOLON))
        printf("AFTER SYNTAX\n");
        node_t* link = cur_tok;
        pars->pos++;

        eq->left = var;
        eq->right = value;

        link->left = eq;
        return link;
    }
    return NULL;
}

node_t* GetExpres(ast_tree* pars)
{
    node_t* root = GetAnd(pars);
    printf(YELLOW "GetAnd in GetExpres = %p\n" RESET, root);
    while (is_op_tok(cur_tok, OR))
    {
        printf(BLUE "IN WHILE\n" RESET);
        node_t* or_node = cur_tok;
        pars->pos++;
        node_t* and_node = GetAnd(pars);
        printf(YELLOW "Another GetAnd in GetExpres = %p\n" RESET, and_node);
        or_node->right = and_node;
        
        or_node->left = root;
        root = or_node; 
    }
    return root;
}

node_t* GetAnd(ast_tree* pars)
{
    node_t* root = GetEq(pars);
    printf(YELLOW "GetEq in GetAnd = %p\n" RESET, root);
    while(is_op_tok(cur_tok, AND))
    {
        node_t* and_node = cur_tok;
        pars->pos++;
        node_t* new_and = GetEq(pars);
        printf(YELLOW "Another GetEq in GetAnd = %p\n" RESET, new_and);
        and_node->right = new_and;
        and_node->left = root;
        
        root = and_node;
    }

    return root;
}

node_t* GetEq(ast_tree* pars)
{
    node_t* root = GetComp(pars);
    printf(YELLOW "GetComp in GetEq = %p\n" RESET, root);
    while((is_op_tok(cur_tok, EQEQ)) || (is_op_tok(cur_tok, NEQ)))
    {
        node_t* eq_node = cur_tok;
        pars->pos++;
        node_t* new_comp = GetComp(pars);
        printf(YELLOW "Another GetComp in GetEq = %p\n" RESET, new_comp);
        eq_node->right = new_comp;
        eq_node->left = root;
        root = eq_node;
    }

    return root;
}

node_t* GetComp(ast_tree* pars)
{
    node_t* root = GetAddSub(pars);
    printf(YELLOW "GetAddSub in GetComp = %p\n" RESET, root);
    while(cur_tok->type == TYPE_OP && (cur_tok->value.op == MORE || cur_tok->value.op == LESS))
    {
        node_t* comp_node = cur_tok;
        pars->pos++;

        node_t* new_addsub = GetAddSub(pars);
        printf(YELLOW "Another GetAddSub in GetComp = %p\n" RESET, new_addsub);
        comp_node->right = new_addsub;
        comp_node->left = root;
        root = comp_node;
    }
    return root;
}

node_t* GetAddSub(ast_tree* pars)
{
    node_t* root = GetMulDiv(pars);
    printf(YELLOW "Another GetMulDiv in GetAddSub = %p\n" RESET, root);
    while ((is_op_tok(cur_tok, ADD)) || (is_op_tok(cur_tok, SUB)))
    {
        node_t* addsub_node = cur_tok;
        pars->pos++;

        node_t* new_mul_div = GetMulDiv(pars);
        printf(YELLOW "Another GatMulDiv in GetAddSub = %p\n" RESET, new_mul_div);

        addsub_node->right = new_mul_div;
        addsub_node->left = root;

        root = addsub_node;
    }
    return root;
}

node_t* GetMulDiv(ast_tree* pars)
{
    node_t* root = GetSign(pars);
    printf(YELLOW "GetSign in GetMulDiv = %p\n" RESET, root);
    while (is_op_tok(cur_tok, MUL) | is_op_tok(cur_tok, DIV))
    {
        node_t* mul_div_node = cur_tok;
        pars->pos++;

        node_t* val = GetSign(pars);
        printf(YELLOW "Another GetSign in GetMulDiv = %p\n" RESET, val);

        mul_div_node->right = val;
        mul_div_node->left = root;

        root = mul_div_node;
    }
    return root;
}

node_t* GetSign(ast_tree* pars)
{
    node_t* ret = NULL;
    if (is_op_tok(cur_tok, SUB))
    {
        node_t* sub_node = cur_tok;
        pars->pos++;

        node_t* val = GetVal(pars);
        sub_node->left = val;
        printf("return sub_node %p\n", sub_node);
        return sub_node;
    }
    else if (is_op_tok(cur_tok, ADD))
    {
        pars->pos++;
        ret = GetVal(pars);
        printf(YELLOW "GetVal in GetSign = %p\n" RESET, ret);
    } 
    else
    {
        ret = GetBracket(pars);
        printf(YELLOW "GetBracket in GetSign = %p\n" RESET, ret);
    }
    return ret;
}

node_t* GetVal(ast_tree* pars)
{
    node_t* root = NULL;
    if (cur_tok->type == TYPE_NUM)
    {
        root = cur_tok;
        pars->pos++;
    }

    else if (cur_tok->type == TYPE_VAR)
    {
        if (var_every(pars->stack, cur_tok->value.str) == LANG_OK)
        {
            root = cur_tok;
            pars->pos++;
        }
        else
        {
            printf("no such var in scope '%s'\n", cur_tok->value.str);
            return NULL;
        }
    }

    else if (is_op_tok(cur_tok, LPAREN))
    {
        pars->pos++;
        root = GetExpres(pars);
        printf(YELLOW "GetExpres in GetVal = %p\n" RESET, root);
        syntax(is_op_tok(cur_tok, RPAREN))
        pars->pos++;
    }
    else if ((is_op_tok(cur_tok, ADD)) || (is_op_tok(cur_tok, SUB)))
    {
        node_t* addsub_node = cur_tok;
        pars->pos++;

        node_t* new_val_node = GetVal(pars);
        printf(YELLOW "GetVal in GetVal = %p\n" RESET, new_val_node);
        addsub_node->right = new_val_node;
        root = addsub_node;
    }

    else if (cur_tok->type == TYPE_FUNC)
    {
        root = GetCall(pars);
    }

    else
        printf(RED "SYNTAX ERROR\n" RESET);

    return root;
}

node_t* GetBracket(ast_tree* pars)
{
    node_t* root  = NULL;

    if (is_op_tok(cur_tok, LPAREN))
    {
        pars->pos++;
        root = GetExpres(pars);
        printf(YELLOW "GetExpres in GetBracket = %p\n" RESET, root);
        syntax(is_op_tok(cur_tok, RPAREN))
        pars->pos++;
        return root;
    }
    else
    { 
        root = GetVal(pars);
        printf(YELLOW "GetVal in GetBracket = %p\n" RESET, root);
        return root;
    }
}

node_t* new_link()
{
    node_t* link = (node_t*) calloc(1, sizeof(node_t));
    link->type = TYPE_LINK;
    return link;
}

node_t* GetPar(ast_tree* pars)
{
    if (is_op_tok(cur_tok, RPAREN))
    {
        pars->pos++;
        return NULL;
    }   

    //syntax(cur_tok->type == TYPE_VAR)
    
    node_t* root = cur_tok;
    node_t* old = NULL;
    var_init(pars->stack, cur_tok->value.str);

    pars->pos++;
    while(true)
    {
        if (is_op_tok(cur_tok, RPAREN))
        {
            pars->pos++;
            break;
        }
        syntax(is_op_tok(cur_tok, COMMA))
        pars->pos++;
        syntax(cur_tok->type = TYPE_VAR)
        node_t* new_param = cur_tok;
        var_init(pars->stack, cur_tok->value.str);
        pars->pos++;
        if (old == NULL)
            root->left = new_param;
        else 
            old->left = new_param;
            
        old = new_param;
    }

    return root;
}

node_t* GetReturn(ast_tree* pars)
{
    syntax(is_op_tok(cur_tok, RETURN))
    node_t* return_node = cur_tok;
    pars->pos++;

    node_t* expres_node = GetExpres(pars);

    syntax(is_op_tok(cur_tok, SEMICOLON))
    node_t* link = cur_tok;
    pars->pos++;


    return_node->left = expres_node;
    link->left = return_node;
    return link;
}

node_t* GetCall(ast_tree* pars)
{
    syntax(cur_tok->type == TYPE_FUNC)
    node_t* func_node = cur_tok;
    pars->pos++;
    if (func_check(pars, func_node->value.str) == LANG_ER)
    {
        printf(RED "NO FUNC WITH THIS NAME\n" RESET);
        return NULL;
    }
    syntax(is_op_tok(cur_tok, LPAREN))
    pars->pos++;
    node_t* args = GetArgs(pars);
    func_node->left = args;
        
    return func_node;
}

LANG_errors func_check(ast_tree* pars, char* func_name)
{
    for (int i = 0; i < pars->func_num; i++)
    {
        if (!strcmp(pars->funcs[i].name, func_name))
            return LANG_OK;
    }
    return  LANG_ER;
}

node_t* GetArgs(ast_tree* pars)
{
    if (is_op_tok(cur_tok, RPAREN))
    {
        pars->pos++;
        return NULL;
    }
    node_t* root = GetExpres(pars);

    while(is_op_tok(cur_tok, COMMA))
    {
        node_t* comma = cur_tok;
        pars->pos++;
        node_t* another_exp = GetExpres(pars);
        comma->left = root;
        comma->right = another_exp;

        root = comma;
    }
    syntax(is_op_tok(cur_tok, RPAREN))
    return root;
}