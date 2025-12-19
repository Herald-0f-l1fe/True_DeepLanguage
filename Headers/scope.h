#ifndef SCOPE
#define SCOPE

#include "main.h"
#include "stack_operations.h"
#include "stack_protection.h"
#include "everything_about_stack.h"

#define MAX_VAR_NUM 100


LANG_errors var_check(char** scope, char* var);
int new_var(char** scope, char* var);
int new_scope(stack_t* stack);
int delete_scope(stack_t* stack);
int var_init(stack_t* stack, char* var);
LANG_errors var_in_scope(stack_t* stack, char* var);
LANG_errors var_every(stack_t* stack, char* var);
void stack_refill(stack_t* stack, stack_t* ret);

#endif