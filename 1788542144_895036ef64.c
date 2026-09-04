#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int value;
} Node;

Node* createNode(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

void insertNode(Node** root, int value) {
    if (*root == NULL) {
        *root = createNode(value);
    } else if (value < (*root)->value) {
        insertNode(&(*root)->value, value);
    } else {
        insertNode(&(*root)->value, value);
    }
}

void inOrderTraversal(Node* root) {
    if (root != NULL) {
        inOrderTraversal(root->left);
        printf("%d ", root->value);
        inOrderTraversal(root->right);
    }
}

int main() {
    srand(time(NULL));
    Node* root = NULL;

    for (int i = 0; i < 10; i++) {
        insertNode(&root, rand() % 100);
    }

    inOrderTraversal(root);

    return 0;
}