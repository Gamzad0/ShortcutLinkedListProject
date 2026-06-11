#include "result_writer.h"

#include <time.h>

FILE* open_result_file(const char* filename) {
    if (filename == NULL) {
        return NULL;
    }

    return fopen(filename, "w");
}

void write_execution_date(FILE* fp) {
    if (fp == NULL) {
        return;
    }

    time_t now = time(NULL);
    struct tm* local_time = localtime(&now);

    if (local_time == NULL) {
        fprintf(fp, "EXECUTION_DATE UNKNOWN\n");
        return;
    }

    char buffer[32];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_time);
    fprintf(fp, "EXECUTION_DATE %s\n", buffer);
}

void close_result_file(FILE* fp) {
    if (fp != NULL) {
        fclose(fp);
    }
}
