#include "treap.h"

int less_comparator_by_priority(TR_Node *head1, TR_Node *head2) {
    return head1->priority < head2->priority ? 1 : 0;
}

int key_comparator(TR_Node *head1, int key) {
    if (head1->key <key) {
        return -1;
    } else if (head1->key > key) {
        return 1;
    }
    return 0;
}

int less_comparator_by_key(TR_Node *head1, int key) {
    if (key_comparator(head1, key) == -1) {
        return 1;
    }
    return 0;
}


E_message create_treap(Treap **head, int(*comparator_better_priority)(TR_Node *, TR_Node *),
    int(*key_comparator)(TR_Node *, int)) {
    if (head == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function create_treap"};
    }
    Treap * temp = (Treap *) malloc(sizeof(Treap));
    if (temp == NULL) {
        return (E_message) {Memory_Error, "Malloc allocated mistake in function create_treap"};
    }
    temp->size = 0;
    temp->comparator_better_priority = comparator_better_priority;
    temp->comparator_by_keys = key_comparator;
    temp->root = NULL;
    *head = temp;
    return STATUS_OK;
}

void destroy_treap_node(TR_Node *node) {
    if (node == NULL) {
        return;
    }
    node->right = NULL;
    node->left = NULL;
    free(node);
}

void destroy_treap_all_nodes(TR_Node *head) {
    if (head == NULL) {
        return;
    }
    destroy_treap_all_nodes(head->right);
    destroy_treap_all_nodes(head->left);
    destroy_treap_node(head);
}

E_message destroy_treap(Treap *head) {
    if (head == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function destroy_treap"};
    }
    destroy_treap_all_nodes(head->root);
    head->root = NULL;
    head->size = 0;
    head->comparator_better_priority = NULL;
    head->comparator_by_keys = NULL;
    free(head);
    return STATUS_OK;
}

E_message create_treap_node(TR_Node **node, int key, int priority) {
    if (node == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function create_treap_node"};
    }
    TR_Node *temp = (TR_Node *) malloc(sizeof(TR_Node));
    if (temp == NULL) {
        return (E_message) {Memory_Error, "Malloc allocated mistake in function create_treap_node"};
    }
    temp->key = key;
    temp->priority = priority;
    temp->left = NULL;
    temp->right = NULL;
    *node = temp;
    return STATUS_OK;
}

TR_Node * merge_treap_nodes(TR_Node *head1, TR_Node *head2, int (*comparator_better_priority)(TR_Node *, TR_Node *)) {
    if (head1 == NULL) {
        return head2;
    }
    if (head2 == NULL) {
        return head1;
    }
    if (comparator_better_priority(head1, head2)) {
        head1->right = merge_treap_nodes(head1->right, head2, comparator_better_priority);
        return head1;
    }
    head2->left = merge_treap_nodes(head1, head2->left, comparator_better_priority);
    return head2;
}

E_message merge_treaps(Treap *head1, Treap *head2, Treap **result) {
    if (result == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function merge_treaps"};
    }
    if (head1->comparator_better_priority != head2->comparator_better_priority) {
        return (E_message) {Different_Comparator_Error, "in merge Heaps must be the same priority comparator"};
    }
    if (head1->comparator_by_keys != head2->comparator_by_keys) {
        return (E_message) {Different_Comparator_Error, "in merge Heaps must be the same key comparator"};
    }
    if (!head1->comparator_by_keys(head1->root, head2->root->key)) {
        return (E_message) {Different_Comparator_Error, "In Treap1 all keys must be < then in Treap 2"};
    }
    Treap *res;
    E_message message = create_treap(&res, head1->comparator_better_priority, head1->comparator_by_keys);
    if (message.status) {
        return message;
    }
    res->size = head1->size + head2->size;
    res->comparator_better_priority = head1->comparator_better_priority;
    res->comparator_by_keys = head1->comparator_by_keys;
    res->root = merge_treap_nodes(head1->root, head2->root, res->comparator_better_priority);
    head1->root = NULL;
    head2->root = NULL;
    destroy_treap(head1);
    destroy_treap(head2);
    *result = res;
    return STATUS_OK;
}

E_message split_nodes(TR_Node * root, int key, int (*comparator_by_keys)(TR_Node *, int), TR_Node **left, TR_Node **right) {
    if (!left || !right) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function split_nodes"};
    }
    if (root == NULL) {
        *left = NULL;
        *right = NULL;
        return STATUS_OK;
    }
    if (comparator_by_keys(root, key)) {
        TR_Node * L_temp = NULL, *R_temp = NULL;
        E_message status = split_nodes(root->right, key, comparator_by_keys, &L_temp, &R_temp);
        if (status.status) {
            return status;
        }
        root->right = L_temp;
        *left = root;
        *right = R_temp;
        return STATUS_OK;
    }
    TR_Node * L_temp = NULL, *R_temp = NULL;
    E_message status = split_nodes(root->left, key, comparator_by_keys, &L_temp, &R_temp);
    if (status.status) {
        return status;
    }
    root->left = R_temp;
    *right = root;
    *left = L_temp;
    return STATUS_OK;
}

E_message split_treap(Treap *head, int key, Treap **left, Treap **right) { //доделать
    if (head == NULL || left == NULL || right == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function split_treap"};
    }
    Treap *L = NULL;
    E_message status = create_treap(&L, head->comparator_better_priority, head->comparator_by_keys);
    if (status.status) {
        return status;
    }
    L->comparator_by_keys = head->comparator_by_keys;
    L->comparator_better_priority = head->comparator_better_priority;
    L->root = NULL;
    Treap * R = NULL;
    status = create_treap(&R, head->comparator_better_priority, head->comparator_by_keys);
    if (status.status) {
        return status;
    }
    R->comparator_by_keys = head->comparator_by_keys;
    R->comparator_better_priority = head->comparator_better_priority;
    R->root = NULL;
    status = split_nodes(head->root, key, head->comparator_by_keys, &L->root, &R->root);
    if (status.status) {
        destroy_treap(L);
        destroy_treap(R);
        return status;
    }
    *left = L;
    *right = R;
    destroy_treap(head);
    return STATUS_OK;
}


E_message insert_treap(Treap *heap, int key, int priority) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function insert_treap_node"};
    }
    TR_Node * L = NULL, * R = NULL;
    TR_Node * temp = NULL;
    E_message status = create_treap_node(&temp, key, priority);
    if (status.status) {
        return status;
    }
    status = split_nodes(heap->root, key, heap->comparator_by_keys, &L, &R);
    if (status.status) {
        return status;
    }
    L = merge_treap_nodes(L, temp, heap->comparator_better_priority);
    heap->root = merge_treap_nodes(L, R, heap->comparator_better_priority);
    heap->size++;
    return STATUS_OK;
}

TR_Node * find_node(TR_Node * root, int key) {
    if (root == NULL) { return NULL; }
    if (root->key == key) {return root;}
    TR_Node *temp1 = find_node(root->left, key);
    TR_Node *temp2 = find_node(root->right, key);
    return temp1 ? temp1 : temp2;
}

E_message find_node_in_heap(const Treap *heap, const int key, TR_Node **result) {
    if (heap == NULL || result == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function find_node_in_heap"};
    }
    *result = find_node(heap->root, key);
    return STATUS_OK;
}

TR_Node * delete_node(TR_Node *root, TR_Node* node, int (*comparator_better_priority)(TR_Node *, TR_Node *)) {
    if (root == NULL) {return NULL;}
    TR_Node *temp = NULL;
    if (root == node) {
        temp = merge_treap_nodes(root->left, root->right, comparator_better_priority);
        destroy_treap_node(root);
        return temp;
    }
    root->right = delete_node(root->right, node, comparator_better_priority);
    root->left = delete_node(root->left, node, comparator_better_priority);
    return root;
}

E_message delete_treap_node(Treap *heap, int key) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function insert_treap_node"};
    }
    TR_Node * L = NULL, * R = NULL, * L2 = NULL, *R2 = NULL;
    E_message message = split_nodes(heap->root, key, heap->comparator_by_keys, &L, &R);
    if (message.status) {
        return message;
    }
    message = split_nodes(R, key + 1, heap->comparator_by_keys, &L2, &R2);
    if (message.status) {
        heap->root = merge_treap_nodes(L, R, heap->comparator_better_priority);
        return message;
    }
    heap->root = merge_treap_nodes(L, R2, heap->comparator_better_priority);
    destroy_treap_all_nodes(L2);
    heap->size--;
    return STATUS_OK;
}

void print_treap_node(TR_Node *head) {
    if (head == NULL) {
        printf("NULL");
        return;
    }
    printf("%d||%d", head->key, head->priority);
}

static void print_treap_subtree(TR_Node *node, const char *prefix, int is_last, char side) {
    printf("%s%s(%c) ", prefix, is_last ? "`-- " : "|-- ", side);
    print_treap_node(node);   // выведет значение или NULL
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

    print_treap_subtree(node->left, new_prefix, 0, 'L');
    print_treap_subtree(node->right, new_prefix, 1, 'R');

    free(new_prefix);
}

E_message print_treap(Treap *heap) {
    if (heap == NULL) {
        return (E_message) {Memory_Error, "Incorrect Pointer in function print_treap"};
    }
    printf("Skew heap (size = %d)\n", (int) heap->size);
    if (heap->root == NULL) {
        printf("(empty)\n");
        return STATUS_OK;
    }

    printf("(root) ");
    print_treap_node(heap->root);
    printf("\n");

    if (heap->root->left != NULL || heap->root->right != NULL) {
        print_treap_subtree(heap->root->left, "", 0, 'L');
        print_treap_subtree(heap->root->right, "", 1, 'R');
    }
    return STATUS_OK;
}





