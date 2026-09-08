#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    return newNode;
}

void insertNode(Node** root, int value) {
    if (*root == NULL) {
        *root = createNode(value);
    } else {
        insertNode(&((*root)->value < value ? (*root)->left : (*root)->right), value);
    }
}

Node* deleteNode(Node* root, int value) {
    if (root == NULL) return root;
    if (value < root->value) {
        root->left = deleteNode(root->left, value);
    } else if (value > root->value) {
        root->right = deleteNode(root->right, value);
    } else {
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }
        Node* temp = root->right;
        while (temp->left != NULL) temp = temp->left;
        root->value = temp->value;
        root->right = deleteNode(root->right, temp->value);
    }
    return root;
}

void inorderTraversal(Node* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("%d ", root->value);
        inorderTraversal(root->right);
    }
}

int main() {
    srand(time(NULL));
    Node* root = NULL;
    for (int i = 0; i < 10; i++) {
        insertNode(&root, rand() % 100);
    }
    inorderTraversal(root);
    printf("\n");
    deleteNode(root, root->value);
    inorderTraversal(root);
    return 0;
}