#include "tokenizator.h"

size_t capacity = 10;
int size = 0;

node_t** tokens()
{
    node_t** all = (node_t**) calloc(capacity, sizeof(node_t*));
    PRP(all)
    return all;
}

node_t** append_token(node_t*** start, node_t* node)
{
    assert(start);
    assert(*start);
    assert(node);
    if (size == (int) (capacity - 2))
    {
        capacity *= 2;
        node_t** new_start = (node_t**) realloc(*start, capacity*(sizeof(node_t*)));
        if (new_start == NULL)
        {
            printf("ERROR in realoc in append, size = %d", size);
            return NULL;
        }
        *start = new_start;
    }
    
    (*start)[size] = node;
    size++;
    return *start;
}

node_t* get_node(char** str)        
{
    assert(str);
    assert(*str);
    skip_spaces(str);
    char* name = (char*) calloc(STRSIZE, sizeof(char));
    node_t* node = (node_t*) calloc(1, sizeof(node_t));
    PRP(name)
    int number = 0;
    sscanf(*str, "%[a-zA-z_] %n", name, &number);
    if (number == 0)
    {
        if (sscanf(*str, "%lf %n", &node->value.d, &number))
        {
            free(node);
            node = getNumber(str);
            free(name);
        }
        else
        {
            free(node);
            node = get_un_op(str);
            free(name);
        }
    }
    else 
    {
        free(node);
        node = get_op_func_var(str, name, number);
    }

    
    return node;
}

operate op_word(char* name)
{
    for (int i = 0; i < oper_size; i++)
    {
        if (!strcmp(operations[i].text, name))
        {
            return operations[i].val;
        }    
    }
    return UNDEF;
}

node_t** tokenize(char** str, size_t* list_size)
{
    node_t** list = tokens();
    ON_DEBUG(printf(GREEN "GET MASS\n" RESET);)
    while(*(*str) != '\0')
    {
        //ON_DEBUG(printf("str is %p, %s, \n", *str, *str);)
        append_token(&list, get_node(str));
    }
    *list_size = (size_t) size;
    return list;
}

void skip_spaces(char** cur_pos)
{
    while (isspace(**cur_pos))
        (*cur_pos)++;
}

node_t* getNumber(char** str)
{
    node_t* node = (node_t*) calloc(1, sizeof(node_t));
    node->type = TYPE_NUM;
    int number = 0;
    sscanf(*str, "%lf%n", &node->value.d, &number);
    (*str) += number;
    return node;
}

node_t* get_un_op(char** str)
{
    char* name = (char*) calloc(STRSIZE, sizeof(char));
    node_t* node = (node_t*) calloc(1, sizeof(node_t));
    int number = 0;
    sscanf(*str, "%[(){}!?+;:,|-*/=]%n", name, &number);
    //ON_DEBUG(printf("number = %d\n", number);)
    operate op = op_word(name);
    if (op == UNDEF)
    {
        printf(RED "ERROR IN READ '%s' \n", name);
    }
    else
    {
        node->type = TYPE_OP;
        node->value.op = op;
        (*str) += number;    
        //ON_DEBUG(printf("number is %d\n", number);)
    }
    free(name); 
    return node;
}

node_t* get_op_func_var(char** str, char* name, int number)
{
    node_t* node = (node_t*) calloc(1, sizeof(node_t));
    operate op = op_word(name);
    if (op == UNDEF)
    {
        node->value.str = name;
        if (*(*str + number) == '(' )
            node->type = TYPE_FUNC;
        else
            node->type = TYPE_VAR;
    }
    else 
    {
        node->type = TYPE_OP;
        node->value.op = op;
        free(name);
    }
    (*str) += number;
    return node;
}