#ifndef READ
#define READ
#include "main.h"
#include <sys/stat.h>

char* read_from_file_to_buffer(long int*, const char*);
long int finding_file_size(const char*);
char* filling_the_buffer_with_text(ssize_t, FILE*);
int line_counter(char*);


#endif

