#include "main.h"
#include "tokenizator.h"
#include "file_read.h"
#include "parser.h"
#include "dump.h"

void print_node(node_t* node);


int main()
{
    ssize_t number = 0;
    char* buffer = read_from_file_to_buffer(&number, "prog.dee");
    char* old_buffer = buffer;
    size_t list_size = 0;
    node_t** list = tokenize(&buffer, &list_size);
    ON_DEBUG(printf("FINISH TOKENIZE\n");)
    ON_DEBUG(for (int i = 0; i < list_size; i++)
    {
        print_node(list[i]);
        // if (list[i]->type == TYPE_VAR || list[i]->type == TYPE_FUNC)
        // {
        //     free(list[i]->value.str);
        // }
        // free(list[i]);
    })
    ast_tree pars = {};
    stack_t stk = {};
    ast_tree_creator(&pars, list, &stk);
    tree_t tree = {};
    node_t* root = GetProg(&pars);
    printf(YELLOW "root = %p" RESET, root);
    tree.root = root;
    graph_dump(&tree);
    
    free(old_buffer);
    ast_tree_destructor(&pars);
    free(list);
    return 0;
}


void print_node(node_t* node)
{
    switch (node->type)
    {
    case TYPE_VAR:
        printf("TYPE VAR, VALUE = '%s'\n", node->value.str);
        break;
        
    case TYPE_NUM:
        printf("TYPE_NUM, value = '%g'\n", node->value.d);
        break;

    case TYPE_FUNC:
        printf("TYPE_FUNC, value = '%s'\n", node->value.str);
        break; 
        
    case TYPE_OP:
        printf("TYPE_OP, value = '%d' || '%s'\n", node->value.op, operations[node->value.op].text);
        break;

    default:
        break;
    }
}