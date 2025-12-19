#include "./file_read.h"

char* read_from_file_to_buffer(ssize_t* size, const char* str)
{
    FILE* fp = fopen(str, "r");
    if (fp == nullptr) 
        printf(RED "File %s didn't open\n" RESET, str);

    *size = finding_file_size(str);

    char* buffer = filling_the_buffer_with_text(*size, fp);

    fclose(fp);
    return buffer;
}

long int finding_file_size(const char* str)
{
    struct stat file_info = {};
    if (stat(str, &file_info) == 0) 
    {
        ON_DEBUG(printf("Size of file %ld\n", file_info.st_size);)
    }
    else
    {
        printf("smth went wrong, erasing all data on hard drive...\n");
    }
    return file_info.st_size;
}

char* filling_the_buffer_with_text(ssize_t size, FILE* fp)
{
    char* buffer = (char*) calloc((size_t) size + 2, sizeof(char));
    if (buffer == nullptr)
        {
        printf(RED "Memory for the buffer was not allocated.\n" RESET);
        return 0;
        }
    size_t buffer_size = fread(buffer, sizeof(char), (size_t) size, fp);

    buffer[buffer_size++] = '\n';
    buffer[buffer_size++] = '\0';

    return buffer;
}