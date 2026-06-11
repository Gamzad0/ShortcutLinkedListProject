#ifndef DATA_LOADER_H
#define DATA_LOADER_H

typedef struct TestData {
    unsigned int seed;
    int count;
    int min_value;
    int max_value;
    int* values;
} TestData;

TestData* load_test_data(const char* filename);
void free_test_data(TestData* data);

#endif
