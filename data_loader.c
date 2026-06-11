#include "data_loader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int read_labeled_unsigned(FILE* fp, const char* expected_label, unsigned int* value) {
    char label[32];
    if (fscanf(fp, "%31s %u", label, value) != 2) {
        return 0;
    }
    return strcmp(label, expected_label) == 0;
}

static int read_labeled_int(FILE* fp, const char* expected_label, int* value) {
    char label[32];
    if (fscanf(fp, "%31s %d", label, value) != 2) {
        return 0;
    }
    return strcmp(label, expected_label) == 0;
}

TestData* load_test_data(const char* filename) {
    if (filename == NULL) {
        return NULL;
    }

    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    TestData* data = (TestData*)malloc(sizeof(TestData));
    if (data == NULL) {
        fclose(fp);
        return NULL;
    }

    data->seed = 0;
    data->count = 0;
    data->min_value = 0;
    data->max_value = 0;
    data->values = NULL;

    if (!read_labeled_unsigned(fp, "SEED", &data->seed) ||
        !read_labeled_int(fp, "COUNT", &data->count) ||
        !read_labeled_int(fp, "MIN", &data->min_value) ||
        !read_labeled_int(fp, "MAX", &data->max_value)) {
        free(data);
        fclose(fp);
        return NULL;
    }

    if (data->count < 0) {
        free(data);
        fclose(fp);
        return NULL;
    }

    if (data->count > 0) {
        data->values = (int*)malloc(sizeof(int) * (size_t)data->count);
        if (data->values == NULL) {
            free(data);
            fclose(fp);
            return NULL;
        }
    }

    for (int i = 0; i < data->count; i++) {
        if (fscanf(fp, "%d", &data->values[i]) != 1) {
            free_test_data(data);
            fclose(fp);
            return NULL;
        }
    }

    fclose(fp);
    return data;
}

void free_test_data(TestData* data) {
    if (data == NULL) {
        return;
    }

    free(data->values);
    free(data);
}
