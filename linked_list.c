#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>

static ListNode* create_node(int data) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("Failed to allocate memory for ListNode.\n");
        return NULL;
    }

    node->data = data;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

LinkedList* ll_create(void) {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    if (list == NULL) {
        printf("Failed to allocate memory for LinkedList.\n");
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

static void add_visit(long long* visit_count) {
    if (visit_count != NULL) {
        (*visit_count)++;
    }
}

void ll_insert_sorted(LinkedList* list, int data) {
    ll_insert_sorted_with_count(list, data, NULL);
}

void ll_insert_sorted_with_count(LinkedList* list, int data, long long* visit_count) {
    if (visit_count != NULL) {
        *visit_count = 0;
    }

    if (list == NULL) {
        return;
    }

    ListNode* new_node = create_node(data);
    if (new_node == NULL) {
        return;
    }

    if (list->head == NULL) {       //첫 데이터일 때
        list->head = new_node;
        list->tail = new_node;
        list->size = 1;
        return;
    }

    add_visit(visit_count);
    if (data <= list->head->data) {     // 새 노드의 데이터가 헤드 데이터 값 이하 일경우
        new_node->next = list->head;
        list->head->prev = new_node;
        list->head = new_node;
        list->size++;
        return;
    }

    add_visit(visit_count);
    if (data >= list->tail->data) {     // 새 노드의 데이터가 테일 데이터 값 이상 일경우
        new_node->prev = list->tail;
        list->tail->next = new_node;
        list->tail = new_node;
        list->size++;
        return;
    }

    //위에서 리턴하지 않았다. == 중간 어딘가에 삽입해야한다.
    ListNode* current = list->head;
    while (current != NULL) {
        add_visit(visit_count);
        if (current->data >= data) {
            break;
        }
        current = current->next;
    }

    new_node->prev = current->prev;
    new_node->next = current;
    current->prev->next = new_node;
    current->prev = new_node;
    list->size++;
}

ListNode* ll_search(LinkedList* list, int target, long long* visit_count) {
    if (visit_count != NULL) {
        *visit_count = 0;
    }

    if (list == NULL) {
        return NULL;
    }

    ListNode* current = list->head;
    while (current != NULL) {
        add_visit(visit_count);

        if (current->data == target) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

void ll_print(LinkedList* list) {
    if (list == NULL) {
        printf("(null list)\n");
        return;
    }

    ListNode* current = list->head;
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

void ll_free(LinkedList* list) {
    if (list == NULL) {
        return;
    }

    ListNode* current = list->head;
    while (current != NULL) {
        ListNode* next = current->next;
        free(current);
        current = next;
    }

    free(list);
}
