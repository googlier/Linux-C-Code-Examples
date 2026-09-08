#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct Node* Tree;

Tree createNode(int value) {
    Tree newNode = (Tree)malloc(sizeof(Node));
    newNode->value = value;
    return newNode;
}

void insert(Tree *root, int value) {
    if (*root == NULL) {
        *root = createNode(value);
    } else if (value < (*root)->value) {
        insert(&(*root)->left, value);
    } else {
        insert(&(*root)->right, value);
    }
}

Tree find(Tree root, int value) {
    if (root == NULL || root->value == value) {
        return root;
    } else if (value < root->value) {
        return find(root->left, value);
    } else {
        return find(root->right, value);
    }
}

int main() {
    srand(time(NULL));
    Tree root = NULL;
    for (int i = 0; i < 10; i++) {
        insert(&root, rand() % 100);
    }

    int searchValue = rand() % 100;
    Tree result = find(root, searchValue);
    if (result != NULL) {
        printf("Value %d found\n", searchValue);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    return 0;
}