#ifndef HEAPS_SKEW_HEAP_H
#define HEAPS_SKEW_HEAP_H
#include "../errors/errors.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Skew_Heap_Node {
    int value;
    struct Skew_Heap_Node *left;
    struct Skew_Heap_Node *right;
} SH_Node;

typedef struct Skew_Heap {
    SH_Node *root;
    size_t size;
    int (*comparator_better_priority)(SH_Node *, SH_Node *);
} Skew_Heap;

int less_comparator_by_priority(SH_Node * head1, SH_Node * head2);
E_message create_skew_heap(Skew_Heap ** head, int (*comparator_better_priority)(SH_Node *, SH_Node *));
E_message destroy_skew_heap(Skew_Heap * head);
E_message merge_skew_heaps(Skew_Heap *head1, Skew_Heap *head2, Skew_Heap ** result);
E_message insert_skew_heap(Skew_Heap * heap, int value);
E_message find_node_in_heap(const Skew_Heap * heap, int value, SH_Node ** result);
E_message delete_skew_heap_node(Skew_Heap * heap, int value);
E_message print_skew_heap(Skew_Heap *heap);


#endif //HEAPS_SKEW_HEAP_H
