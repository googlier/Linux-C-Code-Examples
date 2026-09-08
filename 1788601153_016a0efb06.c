#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    return newNode;
}

void swapNodes(Node** a, Node** b) {
    Node* temp = *a;
    *a = *b;
    *b = temp;
}

void shuffleNodes(Node** array, int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swapNodes(&array[i], &array[j]);
    }
}

void printNodes(Node** array, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]->value);
    }
    printf("\n");
}

int main() {
    Node* nodes[MAX];
    for (int i = 0; i < MAX; i++) {
        nodes[i] = createNode(i);
    }

    shuffleNodes(nodes, MAX);
    printNodes(nodes, MAX);

    for (int i = 0; i < MAX; i++) {
        free(nodes[i]);
    }

    return 0;
}