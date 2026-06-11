#include "correctness_test.h"

#include <stdio.h>

#include "linked_list.h"
#include "shortcut_linked_list.h"

static const int SLL_INITIAL_SHORTCUT_COUNT = 1;
static const int SLL_INDEX_TEST_SHORTCUT_COUNT = 5;

static int run_search_case(const char* name,
                           const int* values,
                           int count,
                           int target,
                           int expected_exists) {
    LinkedList* linked_list = ll_create();
    ShortcutLinkedList* shortcut_list = sll_create(SLL_INITIAL_SHORTCUT_COUNT);

    if (linked_list == NULL || shortcut_list == NULL) {
        printf("[FAIL] %s (list creation failed)\n", name);
        ll_free(linked_list);
        sll_free(shortcut_list);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        ll_insert_sorted(linked_list, values[i]);
        sll_insert_sorted(shortcut_list, values[i]);
    }

    long long ll_visit_count = 0;
    long long sll_visit_count = 0;
    ListNode* ll_result = ll_search(linked_list, target, &ll_visit_count);
    ShortcutNode* sll_result = sll_search(shortcut_list, target, &sll_visit_count);

    int ll_ok = (ll_result != NULL) == expected_exists;
    int sll_ok = (sll_result != NULL) == expected_exists;

    if (expected_exists) {
        ll_ok = ll_ok && ll_result->data == target;
        sll_ok = sll_ok && sll_result->data == target;
    }

    int same_result = (ll_result != NULL) == (sll_result != NULL);
    if (ll_result != NULL && sll_result != NULL) {
        same_result = same_result && ll_result->data == sll_result->data;
    }

    int passed = ll_ok && sll_ok && same_result;
    printf("%s %s\n", passed ? "[PASS]" : "[FAIL]", name);

    if (!passed) {
        printf("  target: %d\n", target);
        printf("  expected exists: %s\n", expected_exists ? "YES" : "NO");
        printf("  linked list found: %s\n", ll_result != NULL ? "YES" : "NO");
        printf("  shortcut linked list found: %s\n", sll_result != NULL ? "YES" : "NO");
    }

    ll_free(linked_list);
    sll_free(shortcut_list);
    return passed;
}

static int run_uniform_shortcut_index_case(void) {
    int values[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    int targets[] = {10, 30, 50, 70, 100};
    int expected_indexes[] = {0, 1, 2, 3, 4};
    int case_count = (int)(sizeof(targets) / sizeof(targets[0]));
    ShortcutLinkedList* shortcut_list = sll_create(SLL_INDEX_TEST_SHORTCUT_COUNT);

    if (shortcut_list == NULL) {
        printf("[FAIL] uniform shortcut index formula (list creation failed)\n");
        return 0;
    }

    for (int i = 0; i < 10; i++) {
        sll_insert_sorted(shortcut_list, values[i]);
    }

    int passed = 1;
    for (int i = 0; i < case_count; i++) {
        int actual_index = sll_get_shortcut_index(shortcut_list, targets[i]);
        if (actual_index != expected_indexes[i]) {
            passed = 0;
            printf("  target %d expected shortcut index %d but got %d\n",
                   targets[i],
                   expected_indexes[i],
                   actual_index);
        }
    }

    printf("%s uniform shortcut index formula\n", passed ? "[PASS]" : "[FAIL]");

    sll_free(shortcut_list);
    return passed;
}

static int run_dynamic_resize_case(void) {
    const int initial_shortcut_count = 1;
    const int resize_trigger_insert_count =
        (initial_shortcut_count * SLL_MAX_NODES_PER_SHORTCUT) + 1;
    ShortcutLinkedList* shortcut_list = sll_create(initial_shortcut_count);

    if (shortcut_list == NULL) {
        printf("[FAIL] dynamic shortcut resizing (list creation failed)\n");
        return 0;
    }

    for (int i = 0; i < resize_trigger_insert_count; i++) {
        sll_insert_sorted(shortcut_list, i * 10);
    }

    int passed = shortcut_list->shortcut_count > 1;
    printf("%s dynamic shortcut resizing\n", passed ? "[PASS]" : "[FAIL]");

    if (!passed) {
        printf("  expected shortcut count to grow beyond 1\n");
        printf("  actual shortcut count: %d\n", shortcut_list->shortcut_count);
    }

    sll_free(shortcut_list);
    return passed;
}

static void print_ll_search_path(LinkedList* list, int target) {
    printf("Linked List search path: ");

    if (list == NULL || list->head == NULL) {
        printf("(empty)\n");
        return;
    }

    ListNode* current = list->head;
    while (current != NULL) {
        printf("%d", current->data);

        if (current->data == target) {
            printf(" (found)\n");
            return;
        }

        current = current->next;
        if (current != NULL) {
            printf(" -> ");
        }
    }

    printf(" (not found)\n");
}

static void print_sll_search_path(ShortcutLinkedList* list, int target) {
    printf("Shortcut Linked List search path: ");

    if (list == NULL || list->head == NULL || list->shortcuts == NULL) {
        printf("(empty)\n");
        return;
    }

    int shortcut_index = sll_get_shortcut_index(list, target);
    ShortcutNode* current = list->shortcuts[shortcut_index];
    if (current == NULL) {
        current = list->head;
    }

    printf("start shortcut[%d]=%d; nodes: ", shortcut_index, current->data);

    if (current->data <= target) {
        while (current != NULL) {
            printf("%d", current->data);

            if (current->data == target) {
                printf(" (found)\n");
                return;
            }

            if (current->data > target) {
                printf(" (passed target, not found)\n");
                return;
            }

            current = current->next;
            if (current != NULL) {
                printf(" -> ");
            }
        }
    } else {
        while (current != NULL) {
            printf("%d", current->data);

            if (current->data == target) {
                printf(" (found)\n");
                return;
            }

            if (current->data < target) {
                printf(" (passed target, not found)\n");
                return;
            }

            current = current->prev;
            if (current != NULL) {
                printf(" -> ");
            }
        }
    }

    printf(" (not found)\n");
}

static void run_demo(void) {
    int values[] = {
        40, 10, 70, 20, 50, 90, 30, 60, 80, 100,
        110, 120, 130, 140, 150, 160, 170, 180, 190, 200,
        210, 220, 230, 240, 250, 260, 270, 280, 290, 300,
        310, 320, 330
    };
    int value_count = (int)(sizeof(values) / sizeof(values[0]));
    int target = 270;
    int missing_target = 35;
    long long ll_visit_count = 0;
    long long sll_visit_count = 0;

    LinkedList* linked_list = ll_create();
    ShortcutLinkedList* shortcut_list = sll_create(SLL_INITIAL_SHORTCUT_COUNT);

    if (linked_list == NULL || shortcut_list == NULL) {
        printf("Failed to create lists for demo.\n");
        ll_free(linked_list);
        sll_free(shortcut_list);
        return;
    }

    for (int i = 0; i < value_count; i++) {
        ll_insert_sorted(linked_list, values[i]);
        sll_insert_sorted(shortcut_list, values[i]);
    }

    printf("\nDEMO\n\n");
    printf("Linked List: ");
    ll_print(linked_list);

    printf("Shortcut Linked List: ");
    sll_print(shortcut_list);

    printf("Shortcuts: ");
    sll_print_shortcuts(shortcut_list);

    ListNode* ll_found = ll_search(linked_list, target, &ll_visit_count);
    ShortcutNode* sll_found = sll_search(shortcut_list, target, &sll_visit_count);

    printf("\nSearch target %d\n", target);
    printf("Linked List found: %s, visit count: %lld\n",
           ll_found != NULL ? "YES" : "NO",
           ll_visit_count);
    print_ll_search_path(linked_list, target);
    printf("Shortcut Linked List found: %s, visit count: %lld\n",
           sll_found != NULL ? "YES" : "NO",
           sll_visit_count);
    print_sll_search_path(shortcut_list, target);

    ll_found = ll_search(linked_list, missing_target, &ll_visit_count);
    sll_found = sll_search(shortcut_list, missing_target, &sll_visit_count);

    printf("\nSearch missing target %d\n", missing_target);
    printf("Linked List found: %s, visit count: %lld\n",
           ll_found != NULL ? "YES" : "NO",
           ll_visit_count);
    print_ll_search_path(linked_list, missing_target);
    printf("Shortcut Linked List found: %s, visit count: %lld\n",
           sll_found != NULL ? "YES" : "NO",
           sll_visit_count);
    print_sll_search_path(shortcut_list, missing_target);

    ll_free(linked_list);
    sll_free(shortcut_list);
}

void run_correctness_tests(void) {
    int total = 0;
    int passed = 0;

    printf("TEST_TYPE CORRECTNESS_TEST\n\n");

    total++;
    passed += run_search_case("empty list search", NULL, 0, 10, 0);

    int single[] = {10};
    total++;
    passed += run_search_case("single node existing value search", single, 1, 10, 1);
    total++;
    passed += run_search_case("single node non-existing value search", single, 1, 20, 0);

    int basic_values[] = {50, 10, 30, 20, 40};
    total++;
    passed += run_search_case("first value search", basic_values, 5, 10, 1);
    total++;
    passed += run_search_case("last value search", basic_values, 5, 50, 1);
    total++;
    passed += run_search_case("middle value search", basic_values, 5, 30, 1);
    total++;
    passed += run_search_case("non-existing value search", basic_values, 5, 35, 0);

    int uniform_values[] = {
        10, 20, 30, 40, 50, 60, 70, 80, 90, 100,
        110, 120, 130, 140, 150, 160, 170, 180, 190, 200,
        210, 220, 230, 240, 250, 260, 270, 280, 290, 300,
        310, 320, 330, 340, 350, 360, 370, 380, 390, 400,
        410
    };
    total++;
    passed += run_search_case(
        "uniform distribution search",
        uniform_values,
        (int)(sizeof(uniform_values) / sizeof(uniform_values[0])),
        370,
        1
    );

    total++;
    passed += run_uniform_shortcut_index_case();

    int skewed_values[] = {1, 1, 2, 2, 3, 1000, 1001, 1002, 1003, 1004};
    total++;
    passed += run_search_case("skewed distribution search", skewed_values, 10, 1002, 1);

    total++;
    passed += run_dynamic_resize_case();

    printf("\nTOTAL %d\n", total);
    printf("PASS %d\n", passed);
    printf("FAIL %d\n", total - passed);

    run_demo();
}
