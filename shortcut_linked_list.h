#ifndef SHORTCUT_LINKED_LIST_H
#define SHORTCUT_LINKED_LIST_H

#define SLL_MAX_NODES_PER_SHORTCUT 8

typedef struct ShortcutNode {
    int data;
    struct ShortcutNode* prev;
    struct ShortcutNode* next;
} ShortcutNode;

typedef struct ShortcutLinkedList {
    ShortcutNode* head;
    ShortcutNode* tail;
    ShortcutNode** shortcuts;
    int size;
    int shortcut_count;
    int min_value;
    int max_value;
} ShortcutLinkedList;

ShortcutLinkedList* sll_create(int shortcut_count);
void sll_insert_sorted(ShortcutLinkedList* list, int data);
void sll_insert_sorted_with_count(ShortcutLinkedList* list, int data, long long* visit_count);
int sll_get_shortcut_index(const ShortcutLinkedList* list, int target);
ShortcutNode* sll_search(ShortcutLinkedList* list, int target, long long* visit_count);
void sll_print(ShortcutLinkedList* list);
void sll_print_shortcuts(ShortcutLinkedList* list);
void sll_free(ShortcutLinkedList* list);

#endif
