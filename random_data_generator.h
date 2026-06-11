#ifndef RANDOM_DATA_GENERATOR_H
#define RANDOM_DATA_GENERATOR_H

void generate_random_data_file(
    const char* filename,
    int count,
    int min_value,
    int max_value,
    unsigned int seed
);

#endif
