#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "treap/treap.h"

int main(void) {
    Treap *heap = NULL;
    E_message status = create_treap(&heap, less_comparator_by_priority, less_comparator_by_key);
    if (status.status) {
        print_error(status);
        return status.status;
    }
    srand(time(NULL));
    int temp[100];
    for (int i = 0; i < 100; i++) {
        temp[i] = rand() % 10000;
        insert_treap(heap, temp[i], rand() % 200);
    }
    print_treap(heap);
    for (int i = 0; i < 100; i++) {
        delete_treap_node(heap, temp[i]);
    }
    print_treap(heap);
    destroy_treap(heap);
    return 0;
}