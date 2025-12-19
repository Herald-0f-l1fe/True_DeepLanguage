#ifndef LANG_DUMP
#define LANG_DUMP

#include "main.h"
#include "tokenizator.h"

LANG_errors edges(const node_t* node, FILE* fp);
LANG_errors create_edge(const node_t* node1, const node_t* node2, FILE* fp);
LANG_errors blocks(const node_t* node, FILE* fp);
LANG_errors create_block(const node_t* node, FILE*  fp);
LANG_errors create_file (FILE* fp, const node_t* node);
LANG_errors graph_dump(const tree_t* tree);
LANG_errors system_graph();
FILE* open_file(const char* file_name);

void create_html(char* new_answer, char* question);
void free_file(const char* name);

#endif