#include <stdio.h>

/*
 * RUN_MODE 선택 방법
 *
 * 1. 정확성 테스트:
 *    - #define RUN_MODE에 MODE_CORRECTNESS 복붙
 * 2. 성능 테스트:
 *    - #define RUN_MODE에 MODE_PERFORMANCE 복붙
 * 3. 랜덤 테스트 데이터 생성:
 *    - #define RUN_MODE에 MODE_GENERATE_RANDOM_DATA 복붙
 *
 * ! 난수 생성 시 범위등 옵션 설정 가능
 * !! 난수 생성 옵션을 변경했다면 무.조.건 난수 생성을 하고 다른 테스트를 돌릴 것.
 */

#define MODE_CORRECTNESS 1
#define MODE_PERFORMANCE 2
#define MODE_GENERATE_RANDOM_DATA 3

#ifndef RUN_MODE
#define RUN_MODE MODE_PERFORMANCE       // 여기서 런모드를 바꾸시면 됩니다.
#endif

#include "project_paths.h"

#if RUN_MODE == MODE_CORRECTNESS
#include "correctness_test.h"
#elif RUN_MODE == MODE_PERFORMANCE
#include "performance_test.h"
#elif RUN_MODE == MODE_GENERATE_RANDOM_DATA
#include "random_data_generator.h"
#endif

#if RUN_MODE == MODE_GENERATE_RANDOM_DATA
#define RANDOM_DATA_SIZE 160000
#define RANDOM_DATA_MIN_VALUE 1
#define RANDOM_DATA_MAX_VALUE 1000000
#define RANDOM_DATA_SEED 20260606
#endif

int main(void) {
#if RUN_MODE == MODE_CORRECTNESS
    run_correctness_tests();
#elif RUN_MODE == MODE_PERFORMANCE
    run_performance_tests();
#elif RUN_MODE == MODE_GENERATE_RANDOM_DATA
    generate_random_data_file(TEST_DATA_FILE,
                              RANDOM_DATA_SIZE,
                              RANDOM_DATA_MIN_VALUE,
                              RANDOM_DATA_MAX_VALUE,
                              RANDOM_DATA_SEED);
#else
    printf("Invalid RUN_MODE value.\n");
#endif

    return 0;
}
