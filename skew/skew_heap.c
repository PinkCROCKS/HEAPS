#include "skew_heap.h"

int less_comparator_by_priority(SH_Node *head1, SH_Node *head2) {
    if (head1->value < head2->value) {
        return 1;
    }
    return 0;
}

E_message create_skew_heap(Skew_Heap **head, int (*comparator_better_priority)(SH_Node *, SH_Node *)) {
    if (head == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function create_skew_heap"};
    }
    Skew_Heap * temp = (Skew_Heap *) malloc(sizeof(Skew_Heap));
    if (temp == NULL) {
        return (E_message) {Memory_Error, "Malloc allocated mistake in function create_skew_heap"};
    }
    temp->size = 0;
    temp->comparator_better_priority = comparator_better_priority;
    temp->root = NULL;
    *head = temp;
    return STATUS_OK;
}

void destroy_skew_heap_node(SH_Node *node) {
    node->right = NULL;
    node->left = NULL;
    free(node);
}

void destroy_skew_heap_all_nodes(SH_Node *head) {
    if (head == NULL) {
        return;
    }
    destroy_skew_heap_all_nodes(head->right);
    destroy_skew_heap_all_nodes(head->left);
    destroy_skew_heap_node(head);
}

E_message destroy_skew_heap(Skew_Heap *head) {
    if (head == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function destroy_skew_heap"};
    }
    destroy_skew_heap_all_nodes(head->root);
    head->root = NULL;
    head->size = 0;
    head->comparator_better_priority = NULL;
    free(head);
    return STATUS_OK;
}

E_message create_skew_heap_node(SH_Node **node, int value) {
    if (node == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function create_skew_heap_node"};
    }
    SH_Node *temp = (SH_Node *) malloc(sizeof(SH_Node));
    if (temp == NULL) {
        return (E_message) {Memory_Error, "Malloc allocated mistake in function create_skew_heap_node"};
    }
    temp->value = value;
    temp->left = NULL;
    temp->right = NULL;
    *node = temp;
    return STATUS_OK;
}

SH_Node * merge_skew_heap_nodes(SH_Node *head1, SH_Node *head2, int (*comparator_better_priority)(SH_Node *, SH_Node *)) {
    if (head1 == NULL) {
        return head2;
    }
    if (head2 == NULL) {
        return head1;
    }
    if (!comparator_better_priority(head1, head2)) {
        SH_Node *temp = head1;
        head1 = head2;
        head2 = temp;
    }
    SH_Node *tmp = head1->left;
    head1->left = merge_skew_heap_nodes(head1->right, head2, comparator_better_priority);
    head1->right = tmp;
    return head1;
}

E_message merge_skew_heaps(Skew_Heap *head1, Skew_Heap *head2, Skew_Heap **result) {
    if (result == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function merge_skew_heaps"};
    }
    if (head1->comparator_better_priority != head2->comparator_better_priority) {
        return (E_message) {Different_Comparator_Error, "in merge Heaps must be the same comparator"};
    }
    Skew_Heap *res;
    E_message message = create_skew_heap(&res, head1->comparator_better_priority);
    if (message.status) {return message;}
    res->size = head1->size + head2->size;
    res->comparator_better_priority = head1->comparator_better_priority;
    res->root = merge_skew_heap_nodes(head1->root, head2->root, res->comparator_better_priority);
    head1->root = NULL;
    head2->root = NULL;
    free(head1);
    free(head2);
    *result = res;
    return STATUS_OK;
}

E_message insert_skew_heap(Skew_Heap *heap, int value) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function insert_skew_heap_node"};
    }
    SH_Node *temp;
    E_message message = create_skew_heap_node(&temp, value);
    if (message.status) {return message;}
    heap->root = merge_skew_heap_nodes(heap->root, temp, heap->comparator_better_priority);
    heap->size++;
    return STATUS_OK;
}

SH_Node * find_node(SH_Node * root, int value) {
    if (root == NULL) { return NULL; }
    if (root->value == value) {return root;}
    SH_Node *temp1 = find_node(root->left, value);
    SH_Node *temp2 = find_node(root->right, value);
    return temp1 ? temp1 : temp2;
}

E_message find_node_in_heap(const Skew_Heap *heap, const int value, SH_Node **result) {
    if (heap == NULL || result == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function find_node_in_heap"};
    }
    *result = find_node(heap->root, value);
    return STATUS_OK;
}

SH_Node * delete_node(SH_Node *root, SH_Node* node, int (*comparator_better_priority)(SH_Node *, SH_Node *)) {
    if (root == NULL) {return NULL;}
    SH_Node *temp = NULL;
    if (root == node) {
        temp = merge_skew_heap_nodes(root->left, root->right, comparator_better_priority);
        destroy_skew_heap_node(root);
        return temp;
    }
    root->right = delete_node(root->right, node, comparator_better_priority);
    root->left = delete_node(root->left, node, comparator_better_priority);
    return root;
}

E_message delete_skew_heap_node(Skew_Heap *heap, int value) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "delete_skew_heap_node"};
    }
    SH_Node * temp = NULL;
    E_message message = find_node_in_heap(heap, value, &temp);
    if (message.status) {return message;}
    if (temp == NULL) {return STATUS_OK;}
    heap->root = delete_node(heap->root, temp, heap->comparator_better_priority);
    heap->size--;
    return STATUS_OK;
}

void print_skew_heap_node(SH_Node *head) {
    if (head == NULL) {
        printf("NULL");
        return;
    }
    printf("%d", head->value);
}

static void print_skew_heap_subtree(SH_Node *node, const char *prefix, int is_last, char side) {
    printf("%s%s(%c) ", prefix, is_last ? "`-- " : "|-- ", side);
    print_skew_heap_node(node);   // выведет значение или NULL
    printf("\n");

    if (node == NULL || (node->left == NULL && node->right == NULL)) {
        return;
    }

    // новый префикс: под не последним ребёнком рисуем вертикальную линию
    size_t len = strlen(prefix);
    char *new_prefix = (char *) malloc(len + 5);
    if (new_prefix == NULL) {
        return;
    }
    memcpy(new_prefix, prefix, len);
    memcpy(new_prefix + len, is_last ? "    " : "|   ", 5); // 5 = 4 символа + '\0'

    print_skew_heap_subtree(node->left, new_prefix, 0, 'L');
    print_skew_heap_subtree(node->right, new_prefix, 1, 'R');

    free(new_prefix);
}

E_message print_skew_heap(Skew_Heap *heap) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function print_skew_heap"};
    }
    printf("Skew heap (size = %d)\n", (int) heap->size);
    if (heap->root == NULL) {
        printf("(empty)\n");
        return STATUS_OK;
    }

    printf("(root) ");
    print_skew_heap_node(heap->root);
    printf("\n");

    if (heap->root->left != NULL || heap->root->right != NULL) {
        print_skew_heap_subtree(heap->root->left, "", 0, 'L');
        print_skew_heap_subtree(heap->root->right, "", 1, 'R');
    }
    return STATUS_OK;
}




