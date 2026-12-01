#ifndef HEAPS_LEFTIST_HEAP_H
#define HEAPS_LEFTIST_HEAP_H

#include "../errors/errors.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Leftist_Heap_Node {
    int value;
    size_t NPL;
    struct Leftist_Heap_Node *left;
    struct Leftist_Heap_Node *right;
} LH_Node;

typedef struct Leftist_Heap {
    LH_Node *root;
    int NPL;
    size_t size;
    int (*comparator_better_priority)(LH_Node *, LH_Node *);
} Leftist_Heap;

int less_comparator_by_priority(LH_Node * head1, LH_Node * head2);
E_message create_leftist_heap(Leftist_Heap ** head, int (*comparator_better_priority)(LH_Node *, LH_Node *));
E_message destroy_leftist_heap(Leftist_Heap * head);
E_message merge_leftist_heaps(Leftist_Heap *head1, Leftist_Heap *head2, Leftist_Heap ** result);
E_message insert_leftist_heap(Leftist_Heap * heap, int value);
E_message find_node_in_heap(const Leftist_Heap * heap, int value, LH_Node ** result);
E_message delete_leftist_heap_node(Leftist_Heap * heap, int value);
E_message print_leftist_heap(Leftist_Heap *heap);

#endif //HEAPS_LEFTIST_HEAP_H
