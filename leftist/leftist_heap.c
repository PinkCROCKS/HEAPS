#include "leftist_heap.h"

int less_comparator_by_priority(LH_Node *head1, LH_Node *head2) {
    if (head1->value < head2->value) {
        return 1;
    }
    return 0;
}

E_message create_leftist_heap(Leftist_Heap **head, int (*comparator_better_priority)(LH_Node *, LH_Node *)) {
    if (head == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function create_leftist_heap"};
    }
    Leftist_Heap * temp = (Leftist_Heap *) malloc(sizeof(Leftist_Heap));
    if (temp == NULL) {
        return (E_message) {Memory_Error, "Malloc allocated mistake in function create_leftist_heap"};
    }
    temp->size = 0;
    temp->NPL = -1;
    temp->comparator_better_priority = comparator_better_priority;
    temp->root = NULL;
    *head = temp;
    return STATUS_OK;
}

void destroy_leftist_heap_node(LH_Node *node) {
    node->right = NULL;
    node->left = NULL;
    node->NPL = 0;
    free(node);
}

void destroy_leftist_heap_all_nodes(LH_Node *head) {
    if (head == NULL) {
        return;
    }
    destroy_leftist_heap_all_nodes(head->right);
    destroy_leftist_heap_all_nodes(head->left);
    destroy_leftist_heap_node(head);
}

E_message destroy_leftist_heap(Leftist_Heap *head) {
    if (head == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function destroy_leftist_heap"};
    }
    destroy_leftist_heap_all_nodes(head->root);
    head->root = NULL;
    head->size = 0;
    head->comparator_better_priority = NULL;
    head->NPL = 0;
    free(head);
    return STATUS_OK;
}

E_message create_leftist_heap_node(LH_Node **node, int value) {
    if (node == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function create_leftist_heap_node"};
    }
    LH_Node *temp = (LH_Node *) malloc(sizeof(LH_Node));
    if (temp == NULL) {
        return (E_message) {Memory_Error, "Malloc allocated mistake in function create_leftist_heap_node"};
    }
    temp->value = value;
    temp->left = NULL;
    temp->right = NULL;
    temp->NPL = 0;
    *node = temp;
    return STATUS_OK;
}

void swap_nodes(LH_Node **node1, LH_Node **node2) {
    LH_Node * temp = *node1;
    *node1 = *node2;
    *node2 = temp;
}

LH_Node * merge_leftist_heap_nodes(LH_Node *head1, LH_Node *head2, int (*comparator_better_priority)(LH_Node *, LH_Node *)) {
    if (head1 == NULL) {
        return head2;
    }
    if (head2 == NULL) {
        return head1;
    }
    if (!comparator_better_priority(head1, head2)) {
        LH_Node *temp = head1;
        head1 = head2;
        head2 = temp;
    }
    head1->right = merge_leftist_heap_nodes(head1->right, head2, comparator_better_priority);
    if (head1->right && head1->left) {
        if (head1->right->NPL > head1->left->NPL) {
            swap_nodes(&head1->right, &head1->left);
        }
    } else if (head1->right) {
        swap_nodes(&head1->right, &head1->left);
    }
    if (head1->right) {
        head1->NPL = head1->right->NPL + 1;
    } else {
        head1->NPL = 0;
    }
    return head1;
}

E_message merge_leftist_heaps(Leftist_Heap *head1, Leftist_Heap *head2, Leftist_Heap **result) {
    if (result == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function merge_leftist_heaps"};
    }
    if (head1->comparator_better_priority != head2->comparator_better_priority) {
        return (E_message) {Different_Comparator_Error, "in merge Heaps must be the same comparator"};
    }
    Leftist_Heap *res;
    E_message message = create_leftist_heap(&res, head1->comparator_better_priority);
    if (message.status) {
        return message;
    }
    res->size = head1->size + head2->size;
    res->comparator_better_priority = head1->comparator_better_priority;
    res->root = merge_leftist_heap_nodes(head1->root, head2->root, res->comparator_better_priority);
    res->NPL = res->root ? res->root->NPL : -1;
    head1->root = NULL;
    head2->root = NULL;
    free(head1);
    free(head2);
    *result = res;
    return STATUS_OK;
}

E_message insert_leftist_heap(Leftist_Heap *heap, int value) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function insert_leftist_heap_node"};
    }
    LH_Node *temp = NULL;
    E_message message = create_leftist_heap_node(&temp, value);
    if (message.status) {
        return message;
    }
    heap->root = merge_leftist_heap_nodes(heap->root, temp, heap->comparator_better_priority);
    heap->NPL = heap->root->NPL;
    heap->size++;
    return STATUS_OK;
}

LH_Node * find_node(LH_Node * root, int value) {
    if (root == NULL) { return NULL; }
    if (root->value == value) {return root;}
    LH_Node *temp1 = find_node(root->left, value);
    LH_Node *temp2 = find_node(root->right, value);
    return temp1 ? temp1 : temp2;
}

E_message find_node_in_heap(const Leftist_Heap *heap, const int value, LH_Node **result) {
    if (heap == NULL || result == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function find_node_in_heap"};
    }
    *result = find_node(heap->root, value);
    return STATUS_OK;
}

LH_Node * find_parent(LH_Node * root, LH_Node * node) {
    if (root == NULL) {
        return NULL;
    }
    if ((root->left == node) || (root->right == node)) {
        return root;
    }
    LH_Node *left_t = find_parent(root->left, node);
    LH_Node *right_t = find_parent(root->right, node);
    return left_t ? left_t : right_t;
}

LH_Node * delete_node(LH_Node *root, LH_Node * node, int (*comparator_better_priority)(LH_Node *, LH_Node *)) {
    LH_Node * temp = merge_leftist_heap_nodes(node->left, node->right, comparator_better_priority);
    destroy_leftist_heap_node(node);
    return merge_leftist_heap_nodes(root, temp, comparator_better_priority);
}

E_message delete_leftist_heap_node(Leftist_Heap *heap, int value) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function delete_leftist_heap_node"};
    }
    LH_Node * temp = NULL;
    E_message message = find_node_in_heap(heap, value, &temp);
    if (message.status) {
        return message;
    }
    if (temp == NULL) {
        return STATUS_OK;
    }
    if (heap->root == temp) {
        LH_Node * tmp = heap->root;
        heap->root = merge_leftist_heap_nodes(heap->root->right, heap->root->left, heap->comparator_better_priority);
        heap->size--;
        heap->NPL = heap->root ? heap->root->NPL : -1;
        destroy_leftist_heap_node(tmp);
        return STATUS_OK;
    }
    LH_Node * parent = find_parent(heap->root, temp);
    if (parent->right == temp) {
        parent->right = NULL;
    }
    else {
        parent->left = NULL;
    }
    heap->root = delete_node(heap->root, temp, heap->comparator_better_priority);
    heap->size--;
    heap->NPL = heap->root ? heap->root->NPL : -1;
    return STATUS_OK;
}

void print_leftist_heap_node(LH_Node *head) {
    if (head == NULL) {
        printf("NULL");
        return;
    }
    printf("%d", head->value);
}

static void print_leftist_heap_subtree(LH_Node *node, const char *prefix, int is_last, char side) {
    printf("%s%s(%c) ", prefix, is_last ? "`-- " : "|-- ", side);
    print_leftist_heap_node(node);   // выведет значение или NULL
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

    print_leftist_heap_subtree(node->left, new_prefix, 0, 'L');
    print_leftist_heap_subtree(node->right, new_prefix, 1, 'R');

    free(new_prefix);
}

E_message print_leftist_heap(Leftist_Heap *heap) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function print_leftist_heap"};
    }
    printf("Skew heap (size = %d)\n", (int) heap->size);
    if (heap->root == NULL) {
        printf("(empty)\n");
        return STATUS_OK;
    }

    printf("(root) ");
    print_leftist_heap_node(heap->root);
    printf("\n");

    if (heap->root->left != NULL || heap->root->right != NULL) {
        print_leftist_heap_subtree(heap->root->left, "", 0, 'L');
        print_leftist_heap_subtree(heap->root->right, "", 1, 'R');
    }
    return STATUS_OK;
}