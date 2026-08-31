#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

Node* create_node(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

typedef struct {
    Node* nodes[10];
    int count;
} Stack;

void push(Stack* stack, Node* node) {
    stack->nodes[stack->count++] = node;
}

Node* pop(Stack* stack) {
    if (stack->count == 0) return NULL;
    return stack->nodes[--stack->count];
}

typedef struct {
    Node* root;
} BinarySearchTree;

Node* insert(BinarySearchTree* tree, Node* node) {
    if (tree->root == NULL) {
        tree->root = node;
    } else {
        Node* current = tree->root;
        Node* parent = NULL;
        while (current != NULL) {
            parent = current;
            if (node->value < current->value) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        if (node->value < parent->value) {
            parent->left = node;
        } else {
            parent->right = node;
        }
    }
    return node;
}

int main() {
    srand(time(NULL));
    Stack stack;
    stack.count = 0;
    BinarySearchTree bst;
    bst.root = NULL;

    for (int i = 0; i < 10; i++) {
        Node* node = create_node(rand() % 100);
        push(&stack, node);
        insert(&bst, node);
    }

    printf("Stack Elements:\n");
    for (int i = stack.count - 1; i >= 0; i--) {
        printf("%d ", stack.nodes[i]->value);
    }
    printf("\n");

    printf("BST Inorder Traversal:\n");
    Node* current = bst.root;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->right;
    }
    printf("\n");

    return 0;
}