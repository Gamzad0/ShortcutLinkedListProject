#ifndef RESULT_WRITER_H
#define RESULT_WRITER_H

#include <stdio.h>

FILE* open_result_file(const char* filename);
void write_execution_date(FILE* fp);
void close_result_file(FILE* fp);

#endif
