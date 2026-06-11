#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct ListNode {
    int data;
    struct ListNode* prev;
    struct ListNode* next;
} ListNode;

typedef struct LinkedList {
    ListNode* head;
    ListNode* tail;
    int size;
} LinkedList;

LinkedList* ll_create(void);
void ll_insert_sorted(LinkedList* list, int data);
void ll_insert_sorted_with_count(LinkedList* list, int data, long long* visit_count);
ListNode* ll_search(LinkedList* list, int target, long long* visit_count);
void ll_print(LinkedList* list);
void ll_free(LinkedList* list);

#endif
