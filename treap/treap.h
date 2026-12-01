#ifndef HEAPS_TREAP_H
#define HEAPS_TREAP_H

#include "../errors/errors.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Treap_Node {
    int key;
    int priority;
    struct Treap_Node *left;
    struct Treap_Node *right;
} TR_Node;

typedef struct Treap {
    TR_Node *root;
    size_t size;
    int (*comparator_by_keys)(TR_Node *, int);
    int (*comparator_better_priority)(TR_Node *, TR_Node *);
} Treap;

int less_comparator_by_priority(TR_Node * head1, TR_Node * head2);
int less_comparator_by_key(TR_Node * head1, int key);
E_message create_treap(Treap ** head, int (*comparator_better_priority)(TR_Node *, TR_Node *), int (*key_comparator)(TR_Node *, int));
E_message destroy_treap(Treap * head);
E_message merge_treaps(Treap *head1, Treap *head2, Treap ** result);
E_message split_treap(Treap *head, int key, Treap ** left, Treap ** right);
E_message insert_treap(Treap* heap, int value, int priority);
E_message find_node_in_heap(const Treap * heap, int value, TR_Node ** result);
E_message delete_treap_node(Treap * heap, int value);
E_message print_treap(Treap *heap);

#endif //HEAPS_TREAP_H
