#include "./scope.h"

LANG_errors var_check(char** scope, char* var)
{   
    for (int i = 0; (i < MAX_VAR_NUM); i++)
    {
        if (scope[i] != NULL) 
        {
            if (!strcmp(var, scope[i]))
                return LANG_OK;
        }
    } 
    return LANG_ER;
}

LANG_errors var_in_scope(stack_t* stack, char* var)
{
    LANG_errors in = LANG_ER;
    char** scope = NULL;
    stack_pop(stack, &scope);
    printf("scope = %p\n", scope);
    in = var_check(scope, var);
    stack_push(stack, scope);
    return in;
}

LANG_errors var_every(stack_t* stack, char* var)
{
    stack_t ret = {};
    stack_creator(&ret, stack->size);
    char** scope = NULL;
    stack_pop(stack, &scope);
    while((var_check(scope, var) != LANG_OK))
    {
        stack_push(&ret, scope);
        if (stack->size > 0)
            stack_pop(stack, &scope);
        else 
            break;
    }
    if (var_check(scope, var) == LANG_OK)
    {
        stack_push(stack, scope);
        stack_refill(stack, &ret);
        stack_destructor(&ret);
        return LANG_OK;
    }
    else
    {
        stack_push(stack, scope);
        stack_refill(stack, &ret);
        stack_destructor(&ret);
    }
    return LANG_ER;
}

void stack_refill(stack_t* stack, stack_t* ret)
{
    char** scope = NULL;
    while(ret->size > 0)
    {
        stack_pop(ret, &scope);
        stack_push(stack, scope);
    }
}

//Нужно добавить функцию добавления области видимости, чтобы потом в неё загруать переменные, если var_check выдаёт 0
//таким образом я смогу входя в GetBody добавлять scope, а потом использовать его для переменных.
//Добавить данные функции нужно точно d GetBody, GetVarInit, GetVar и т.п.
//после чего проверить как всё это работает на скинутом мне дереве


int new_var(char** scope, char* var)
{
    if (scope == NULL)
        return LANG_ER;

    for (int i = 0; i < MAX_VAR_NUM; i++)
    {
        if (scope[i] == NULL)
        {
            scope[i] = var;
            return LANG_OK;
        }
    }
    return LANG_ER;
}

int new_scope(stack_t* stack)
{
    char** new_scope = (char**) calloc(MAX_VAR_NUM, sizeof(char*));
    if (new_scope == NULL)
    {
        printf(RED "MEMORY WAS NOT ALLOCATED\n" RESET);
        return LANG_ER;
    }
    
    stack_push(stack, new_scope);
    return LANG_OK;
}

int delete_scope(stack_t* stack)
{
    char** delete_scope = NULL;
    stack_pop(stack, &delete_scope);
    for (int i = 0; (i < MAX_VAR_NUM) && delete_scope[i] != NULL; i++)
    {
        //free(delete_scope[i]);
    }
    //free(delete_scope);
    return LANG_OK;
}

int var_init(stack_t* stack, char* var)
{
    char** scope = NULL;
    stack_pop(stack, &scope);
    printf(BLUE "scope = %p" RESET, scope);
    if (var_check(scope, var))
    {
        if (new_var(scope, var))
        {
            stack_push(stack, scope);
            return LANG_OK;
        }
        else    
        {
            stack_push(stack, scope);
            return LANG_ER;
        }
    }
    return LANG_ER;
}



