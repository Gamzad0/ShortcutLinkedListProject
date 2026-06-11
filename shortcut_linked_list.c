#include "shortcut_linked_list.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static ShortcutNode* create_shortcut_node(int data) {  // 새 노드를 생성하고 링크 값을 초기화한다.
    ShortcutNode* node = (ShortcutNode*)malloc(sizeof(ShortcutNode));
    if (node == NULL) {
        printf("Failed to allocate memory for ShortcutNode.\n");
        return NULL;
    }

    node->data = data;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

static void add_visit(long long* visit_count) {  // 탐색 방문 횟수를 1 증가시킨다.
    if (visit_count != NULL) {
        (*visit_count)++;
    }
}

static long double absolute_difference(int value, long double reference) {  // 정수 값과 기준값의 절대 차이를 계산한다.
    long double difference = (long double)value - reference;
    return difference < 0.0L ? -difference : difference;
}

static long double get_uniform_reference_value(const ShortcutLinkedList* list, int shortcut_index) {  // 바로가기 인덱스가 담당할 값 구간의 중앙 기준값을 계산한다.
    if (list == NULL || list->shortcut_count <= 0 || list->max_value == list->min_value) {
        return 0.0L;
    }

    long double range = (long double)list->max_value - (long double)list->min_value;
    long double ratio = ((long double)shortcut_index + 0.5L) / (long double)list->shortcut_count;
    return (long double)list->min_value + (range * ratio);
}

static int expand_shortcuts_if_needed(ShortcutLinkedList* list) {  // 노드 수가 많아지면 바로가기 배열 크기를 확장한다.
    int resized_any = 0;

    if (list == NULL || list->shortcuts == NULL || list->shortcut_count <= 0) {
        return 0;
    }

    while ((long long)list->size > (long long)list->shortcut_count * SLL_MAX_NODES_PER_SHORTCUT) {
        if (list->shortcut_count > INT_MAX / 2) {
            return resized_any;
        }

        int old_count = list->shortcut_count;
        int new_count = old_count * 2;
        ShortcutNode** resized = (ShortcutNode**)realloc(
            list->shortcuts,
            sizeof(ShortcutNode*) * (size_t)new_count
        );

        if (resized == NULL) {
            printf("Failed to resize shortcuts.\n");
            return resized_any;
        }

        list->shortcuts = resized;
        list->shortcut_count = new_count;
        resized_any = 1;

        for (int i = old_count; i < new_count; i++) {
            list->shortcuts[i] = NULL;
        }
    }

    return resized_any;
}

int sll_get_shortcut_index(const ShortcutLinkedList* list, int target) {  // 목표값이 속할 바로가기 인덱스를 계산한다.
    if (list == NULL || list->shortcut_count <= 1 || list->size <= 1) {
        return 0;
    }

    if (target <= list->min_value) {
        return 0;
    }

    if (target >= list->max_value) {
        return list->shortcut_count - 1;
    }

    if (list->max_value == list->min_value) {
        return 0;
    }

    long double range = (long double)list->max_value - (long double)list->min_value;
    long double offset = (long double)target - (long double)list->min_value;
    int index = (int)((offset / range) * (long double)list->shortcut_count);

    if (index < 0) {
        index = 0;
    }
    if (index >= list->shortcut_count) {
        index = list->shortcut_count - 1;
    }

    return index;
}

static ShortcutNode* get_shortcut_anchor(const ShortcutLinkedList* list, int target) {  // 목표값 탐색을 시작할 가장 가까운 바로가기 노드를 찾는다.
    if (list == NULL || list->head == NULL) {
        return NULL;
    }

    if (list->shortcuts == NULL || list->shortcut_count <= 0) {
        return list->head;
    }

    int shortcut_index = sll_get_shortcut_index(list, target);

    ShortcutNode* anchor = list->shortcuts[shortcut_index];
    if (anchor != NULL) {
        return anchor;
    }

    for (int offset = 1; offset < list->shortcut_count; offset++) {
        int left_index = shortcut_index - offset;
        int right_index = shortcut_index + offset;

        if (left_index >= 0) {
            if (list->shortcuts[left_index] != NULL) {
                return list->shortcuts[left_index];
            }
        }

        if (right_index < list->shortcut_count) {
            if (list->shortcuts[right_index] != NULL) {
                return list->shortcuts[right_index];
            }
        }
    }

    return list->head;
}

static ShortcutNode* find_insert_position_with_shortcut(ShortcutLinkedList* list,
                                                        int data,
                                                        long long* visit_count) {  // 바로가기를 이용해 새 노드를 삽입할 위치를 찾는다.
    ShortcutNode* current = get_shortcut_anchor(list, data);
    if (current == NULL) {
        return NULL;
    }

    add_visit(visit_count);
    if (current->data < data) {
        while (current->next != NULL) {
            current = current->next;
            add_visit(visit_count);
            if (current->data >= data) {
                return current;
            }
        }

        return NULL;
    }

    while (current->prev != NULL) {
        ShortcutNode* previous = current->prev;
        add_visit(visit_count);
        if (previous->data < data) {
            break;
        }
        current = previous;
    }

    return current;
}

ShortcutLinkedList* sll_create(int shortcut_count) {  // 지정한 개수의 바로가기를 가진 리스트를 생성한다.
    if (shortcut_count <= 0) {
        shortcut_count = 1;
    }

    ShortcutLinkedList* list = (ShortcutLinkedList*)malloc(sizeof(ShortcutLinkedList));
    if (list == NULL) {
        printf("Failed to allocate memory for ShortcutLinkedList.\n");
        return NULL;
    }

    list->shortcuts = (ShortcutNode**)calloc((size_t)shortcut_count, sizeof(ShortcutNode*));
    if (list->shortcuts == NULL) {
        printf("Failed to allocate memory for shortcuts.\n");
        free(list);
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    list->shortcut_count = shortcut_count;
    list->min_value = 0;
    list->max_value = 0;
    return list;
}

void sll_insert_sorted(ShortcutLinkedList* list, int data) {  // 방문 횟수 기록 없이 값을 정렬된 위치에 삽입한다.
    sll_insert_sorted_with_count(list, data, NULL);
}

static void sll_rebuild_shortcuts_internal(ShortcutLinkedList* list) {  // 현재 리스트 상태에 맞게 바로가기 배열을 다시 구성한다.
    if (list == NULL || list->shortcuts == NULL || list->shortcut_count <= 0) {
        return;
    }

    for (int i = 0; i < list->shortcut_count; i++) {
        list->shortcuts[i] = NULL;
    }

    if (list->size == 0) {
        return;
    }

    if (list->shortcut_count == 1 || list->size == 1) {
        for (int i = 0; i < list->shortcut_count; i++) {
            list->shortcuts[i] = list->head;
        }
        return;
    }

    if (list->max_value == list->min_value) {
        for (int i = 0; i < list->shortcut_count; i++) {
            list->shortcuts[i] = list->head;
        }
        return;
    }

    ShortcutNode* closest = list->head;
    for (int i = 0; i < list->shortcut_count; i++) {
        long double reference = get_uniform_reference_value(list, i);

        while (closest->next != NULL) {
            if (absolute_difference(closest->next->data, reference) >
                absolute_difference(closest->data, reference)) {
                break;
            }
            closest = closest->next;
        }

        list->shortcuts[i] = closest;
    }
}

void sll_insert_sorted_with_count(ShortcutLinkedList* list, int data, long long* visit_count) {  // 방문 횟수를 기록하며 값을 정렬된 위치에 삽입한다.
    if (visit_count != NULL) {
        *visit_count = 0;
    }

    if (list == NULL) {
        return;
    }

    ShortcutNode* new_node = create_shortcut_node(data);
    if (new_node == NULL) {
        return;
    }

    if (list->head == NULL) {       //최초 삽입 시
        list->head = new_node;
        list->tail = new_node;
        list->size = 1;
        list->min_value = data;
        list->max_value = data;
        return;
    }

    add_visit(visit_count);
    if (data <= list->head->data) {     //노드가 헤드쪽으로 삽입될 경우
        new_node->next = list->head;
        list->head->prev = new_node;
        list->head = new_node;
    } else {
        add_visit(visit_count);
        if (data >= list->tail->data) { //노드가 테일쪽으로 삽입될 경우
            new_node->prev = list->tail;
            list->tail->next = new_node;
            list->tail = new_node;
        } else {        //노드가 중간 ==> 바로가기를 이용햔 탐색
            ShortcutNode* current = find_insert_position_with_shortcut(list, data, visit_count);
            if (current == NULL) {  //적절한 바로가기가 없다 => 새 노드보다 큰 노드 못찾음 => 테일쪽으로 삽입
                new_node->prev = list->tail;
                list->tail->next = new_node;
                list->tail = new_node;
            } else {    //current를 찾으면 노드는 그 앞에 삽입된다.
                new_node->prev = current->prev;
                new_node->next = current;
                current->prev->next = new_node;
                current->prev = new_node;
            }
        }
    }

    list->size++;
    list->min_value = list->head->data;
    list->max_value = list->tail->data;
    if (expand_shortcuts_if_needed(list)) {
        sll_rebuild_shortcuts_internal(list);
    }
}

ShortcutNode* sll_search(ShortcutLinkedList* list, int target, long long* visit_count) {  // 바로가기를 이용해 목표값을 탐색하고 방문 횟수를 기록한다.
    if (visit_count != NULL) {
        *visit_count = 0;
    }

    if (list == NULL || list->head == NULL || list->shortcuts == NULL) {
        return NULL;
    }

    int shortcut_index = sll_get_shortcut_index(list, target);
    ShortcutNode* current = list->shortcuts[shortcut_index];
    if (current == NULL) {
        current = list->head;
    }

    if (current->data <= target) {
        while (current != NULL) {
            add_visit(visit_count);

            if (current->data == target) {
                return current;
            }

            if (current->data > target) {
                return NULL;
            }

            current = current->next;
        }
    } else {
        while (current != NULL) {
            add_visit(visit_count);

            if (current->data == target) {
                return current;
            }

            if (current->data < target) {
                return NULL;
            }

            current = current->prev;
        }
    }

    return NULL;
}

void sll_print(ShortcutLinkedList* list) {  // 리스트의 전체 노드 값을 순서대로 출력한다.
    if (list == NULL) {
        printf("(null list)\n");
        return;
    }

    ShortcutNode* current = list->head;
    printf("[");
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) {
            printf(" <-> ");
        }
        current = current->next;
    }
    printf("]\n");
}

void sll_print_shortcuts(ShortcutLinkedList* list) {  // 바로가기 배열이 가리키는 노드 값을 출력한다.
    if (list == NULL || list->shortcuts == NULL) {
        printf("(null shortcuts)\n");
        return;
    }

    printf("[");
    for (int i = 0; i < list->shortcut_count; i++) {
        if (list->shortcuts[i] == NULL) {
            printf("NULL");
        } else {
            printf("%d", list->shortcuts[i]->data);
        }

        if (i < list->shortcut_count - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void sll_free(ShortcutLinkedList* list) {  // 리스트의 모든 노드와 바로가기 배열 메모리를 해제한다.
    if (list == NULL) {
        return;
    }

    ShortcutNode* current = list->head;
    while (current != NULL) {
        ShortcutNode* next = current->next;
        free(current);
        current = next;
    }

    free(list->shortcuts);
    free(list);
}
