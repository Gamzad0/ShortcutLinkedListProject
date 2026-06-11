#include "random_data_generator.h"

#include <stdio.h>
#include <stdlib.h>

static int generate_uniform_value(int min_value, int max_value) {
    long long range = (long long)max_value - (long long)min_value + 1LL;

    if (range <= 1) {       //이상치 처리
        return min_value;
    }


    if (range <= (long long)RAND_MAX + 1LL) {   //메인 난수 처리
        long long bucket_count = (long long)RAND_MAX + 1LL;     //rand()가 만들 수 있는 수의 개수
        long long limit = bucket_count - (bucket_count % range);    //range의 정수배로 제한 설정
        int random_value = 0;

        do {
            random_value = rand();
        } while ((long long)random_value >= limit);

        return min_value + (int)((long long)random_value % range);
    }


    //큰 값 처리
    long double ratio = (long double)rand() / ((long double)RAND_MAX + 1.0L);
    return min_value + (int)(ratio * (long double)range);
}

void generate_random_data_file(
    const char* filename,
    int count,
    int min_value,
    int max_value,
    unsigned int seed
) {
    if (filename == NULL) {
        printf("Invalid filename.\n");
        return;
    }

    if (count < 0) {
        printf("Count must be zero or positive.\n");
        return;
    }

    if (min_value > max_value) {
        int temp = min_value;
        min_value = max_value;
        max_value = temp;
    }

    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Failed to open file for writing: %s\n", filename);
        return;
    }

    srand(seed);

    fprintf(fp, "SEED %u\n", seed);
    fprintf(fp, "COUNT %d\n", count);
    fprintf(fp, "MIN %d\n", min_value);
    fprintf(fp, "MAX %d\n\n", max_value);

    for (int i = 0; i < count; i++) {
        int value = generate_uniform_value(min_value, max_value);
        fprintf(fp, "%d\n", value);
    }

    fclose(fp);

    printf("Random data file generated: %s\n", filename);
    printf("SEED %u\n", seed);
    printf("COUNT %d\n", count);
    printf("MIN %d\n", min_value);
    printf("MAX %d\n", max_value);
}