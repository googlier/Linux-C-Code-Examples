#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node **nodes;
    int size;
} LinkedList;

void initLinkedList(LinkedList *list) {
    list->nodes = malloc(sizeof(Node*) * ARRAY_SIZE);
    list->size = 0;
}

void insertNode(LinkedList *list, int value) {
    if (list->size < ARRAY_SIZE) {
        Node *newNode = malloc(sizeof(Node));
        newNode->value = value;
        list->nodes[list->size] = newNode;
        list->size++;
    }
}

int searchNode(LinkedList *list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i]->value == value) {
            return i;
        }
    }
    return -1;
}

void freeLinkedList(LinkedList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = searchNode(&list, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    freeLinkedList(&list);
    return 0;
}