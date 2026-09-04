#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    return newNode;
}

void insertNode(Node** list, int* size, Node* newNode) {
    if (*size >= ARRAY_SIZE) {
        printf("List is full\n");
        return;
    }
    list[*size] = newNode;
    (*size)++;
}

void printList(Node** list, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", list[i]->value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Node* list[ARRAY_SIZE];
    int size = 0;

    for (int i = 0; i < 15; i++) {
        insertNode(list, &size, createNode(rand() % 100));
    }

    printList(list, size);

    for (int i = 0; i < size; i++) {
        free(list[i]);
    }

    return 0;
}