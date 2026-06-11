#include "performance_test.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "data_loader.h"
#include "linked_list.h"
#include "project_paths.h"
#include "result_writer.h"
#include "shortcut_linked_list.h"

static const int SEARCH_SAMPLE_RATIO_PERCENT = 10;
static const int SLL_INITIAL_SHORTCUT_COUNT = 1;

static void write_both(FILE* fp, const char* format, ...) {
    va_list args;

    va_start(args, format);
    vprintf(format, args);
    va_end(args);

    if (fp != NULL) {
        va_start(args, format);
        vfprintf(fp, format, args);
        va_end(args);
    }
}

static void write_section_header(FILE* fp, const char* title) {
    write_both(fp, "===== %s =====\n", title);
}

static double elapsed_milliseconds(clock_t start, clock_t end) {
    return ((double)(end - start) * 1000.0) / CLOCKS_PER_SEC;
}

static double average_microseconds(double elapsed_ms, int count) {
    if (count <= 0) {
        return 0.0;
    }

    return (elapsed_ms * 1000.0) / (double)count;
}

static double average_visits(long long visit_count, int count) {
    if (count <= 0) {
        return 0.0;
    }

    return (double)visit_count / (double)count;
}

static int calculate_search_sample_count(int count) {
    int sample_count = (int)(((long long)count * SEARCH_SAMPLE_RATIO_PERCENT) / 100);

    if (sample_count < 1) {
        sample_count = 1;
    }

    if (sample_count > count) {
        sample_count = count;
    }

    return sample_count;
}

static int* create_random_sample_indices(int count, int sample_count, unsigned int seed) {
    int* indices = (int*)malloc(sizeof(int) * (size_t)count);
    if (indices == NULL) {
        return NULL;
    }

    for (int i = 0; i < count; i++) {
        indices[i] = i;
    }

    srand(seed);
    for (int i = 0; i < sample_count; i++) {
        int remaining = count - i;
        int swap_offset = rand() % remaining;
        int swap_index = i + swap_offset;
        int temp = indices[i];
        indices[i] = indices[swap_index];
        indices[swap_index] = temp;
    }

    return indices;
}

void run_performance_tests(void) {
    const char* data_file = TEST_DATA_FILE;
    TestData* test_data = load_test_data(data_file);
    FILE* fp = open_result_file(PERFORMANCE_RESULT_FILE);

    if (fp != NULL) {
        write_execution_date(fp);
        fprintf(fp, "TEST_TYPE PERFORMANCE_TEST\n\n");
    }

    printf("TEST_TYPE PERFORMANCE_TEST\n\n");

    if (test_data == NULL) {
        write_both(fp, "Failed to load %s\n", data_file);
        write_both(fp, "Run MODE_GENERATE_RANDOM_DATA first.\n");
        close_result_file(fp);
        return;
    }

    if (test_data->count <= 0 || test_data->values == NULL) {
        write_both(fp, "No test data available.\n");
        free_test_data(test_data);
        close_result_file(fp);
        return;
    }

    LinkedList* linked_list = ll_create();
    ShortcutLinkedList* shortcut_list = sll_create(SLL_INITIAL_SHORTCUT_COUNT);

    if (linked_list == NULL || shortcut_list == NULL) {
        write_both(fp, "Failed to create lists.\n");
        ll_free(linked_list);
        sll_free(shortcut_list);
        free_test_data(test_data);
        close_result_file(fp);
        return;
    }

    int search_sample_count = calculate_search_sample_count(test_data->count);
    int* search_sample_indices = create_random_sample_indices(
        test_data->count,
        search_sample_count,
        test_data->seed ^ 0x9E3779B9u   //매직넘버로 시드 변형
    );

    if (search_sample_indices == NULL) {
        write_both(fp, "Failed to create search sample indices.\n");
        ll_free(linked_list);
        sll_free(shortcut_list);
        free_test_data(test_data);
        close_result_file(fp);
        return;
    }

    long long ll_insert_visit_count = 0;
    long long sll_insert_visit_count = 0;

    clock_t ll_insert_start = clock();
    for (int i = 0; i < test_data->count; i++) {
        long long visit_count = 0;
        ll_insert_sorted_with_count(linked_list, test_data->values[i], &visit_count);
        ll_insert_visit_count += visit_count;
    }
    clock_t ll_insert_end = clock();

    clock_t sll_insert_start = clock();
    for (int i = 0; i < test_data->count; i++) {
        long long visit_count = 0;
        sll_insert_sorted_with_count(shortcut_list, test_data->values[i], &visit_count);
        sll_insert_visit_count += visit_count;
    }
    clock_t sll_insert_end = clock();

    double ll_insert_ms = elapsed_milliseconds(ll_insert_start, ll_insert_end);
    double sll_insert_ms = elapsed_milliseconds(sll_insert_start, sll_insert_end);

    int ll_found_count = 0;
    int sll_found_count = 0;
    long long ll_total_visit_count = 0;
    long long sll_total_visit_count = 0;

    clock_t ll_search_start = clock();
    for (int i = 0; i < search_sample_count; i++) {
        int target = test_data->values[search_sample_indices[i]];
        long long visit_count = 0;
        ListNode* result = ll_search(linked_list, target, &visit_count);
        if (result != NULL) {
            ll_found_count++;
        }
        ll_total_visit_count += visit_count;
    }
    clock_t ll_search_end = clock();

    clock_t sll_search_start = clock();
    for (int i = 0; i < search_sample_count; i++) {
        int target = test_data->values[search_sample_indices[i]];
        long long visit_count = 0;
        ShortcutNode* result = sll_search(shortcut_list, target, &visit_count);
        if (result != NULL) {
            sll_found_count++;
        }
        sll_total_visit_count += visit_count;
    }
    clock_t sll_search_end = clock();

    double ll_search_ms = elapsed_milliseconds(ll_search_start, ll_search_end);
    double sll_search_ms = elapsed_milliseconds(sll_search_start, sll_search_end);

    write_section_header(fp, "Test Metadata");
    write_both(fp, "DATA_FILE %s\n", data_file);
    write_both(fp, "SEED %u\n", test_data->seed);
    write_both(fp, "COUNT %d\n", test_data->count);
    write_both(fp, "MIN %d\n", test_data->min_value);
    write_both(fp, "MAX %d\n", test_data->max_value);
    write_both(fp, "MAX_NODES_PER_SHORTCUT %d\n", SLL_MAX_NODES_PER_SHORTCUT);
    write_both(fp, "INITIAL_SHORTCUT_COUNT %d\n", SLL_INITIAL_SHORTCUT_COUNT);
    write_both(fp, "SHORTCUT_COUNT %d\n\n", shortcut_list->shortcut_count);
    write_both(fp, "SEARCH_SAMPLE_COUNT %d\n", search_sample_count);
    write_both(fp, "SEARCH_SAMPLE_RATIO %d%%\n\n", SEARCH_SAMPLE_RATIO_PERCENT);

    write_section_header(fp, "Insertion Performance");
    write_both(fp, "Linked List\n");
    write_both(fp, "- Total CPU Time: %.3f ms\n", ll_insert_ms);
    write_both(fp, "- Average CPU Time Per Insert: %.6f us\n",
               average_microseconds(ll_insert_ms, test_data->count));
    write_both(fp, "- Total Visit Count: %lld\n", ll_insert_visit_count);
    write_both(fp, "- Average Visit Count Per Insert: %.6f\n\n",
               average_visits(ll_insert_visit_count, test_data->count));

    write_both(fp, "Shortcut Linked List\n");
    write_both(fp, "- Total CPU Time: %.3f ms\n", sll_insert_ms);
    write_both(fp, "- Average CPU Time Per Insert: %.6f us\n",
               average_microseconds(sll_insert_ms, test_data->count));
    write_both(fp, "- Total Visit Count: %lld\n", sll_insert_visit_count);
    write_both(fp, "- Average Visit Count Per Insert: %.6f\n\n",
               average_visits(sll_insert_visit_count, test_data->count));

    write_section_header(fp, "Search Performance");
    write_both(fp, "Linked List\n");
    write_both(fp, "- Sample Count: %d\n", search_sample_count);
    write_both(fp, "- Found Count: %d\n", ll_found_count);
    write_both(fp, "- CPU Time: %.6f ms\n", ll_search_ms);
    write_both(fp, "- Average CPU Time Per Search: %.6f us\n",
               average_microseconds(ll_search_ms, search_sample_count));
    write_both(fp, "- Total Visit Count: %lld\n", ll_total_visit_count);
    write_both(fp, "- Average Visit Count Per Search: %.6f\n\n",
               average_visits(ll_total_visit_count, search_sample_count));

    write_both(fp, "Shortcut Linked List\n");
    write_both(fp, "- Sample Count: %d\n", search_sample_count);
    write_both(fp, "- Found Count: %d\n", sll_found_count);
    write_both(fp, "- CPU Time: %.6f ms\n", sll_search_ms);
    write_both(fp, "- Average CPU Time Per Search: %.6f us\n",
               average_microseconds(sll_search_ms, search_sample_count));
    write_both(fp, "- Total Visit Count: %lld\n", sll_total_visit_count);
    write_both(fp, "- Average Visit Count Per Search: %.6f\n\n",
               average_visits(sll_total_visit_count, search_sample_count));

    free(search_sample_indices);
    ll_free(linked_list);
    sll_free(shortcut_list);
    free_test_data(test_data);
    close_result_file(fp);
}
