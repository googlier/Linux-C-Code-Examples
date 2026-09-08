#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int value;
} Node;

typedef struct {
    Node** nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node**)malloc(sizeof(Node*) * ARRAY_SIZE);
    list->size = 0;
    return list;
}

void addNode(LinkedList* list, int value) {
    if (list->size < ARRAY_SIZE) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->value = value;
        list->nodes[list->size++] = newNode;
    }
}

int findNode(LinkedList* list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i]->value == value) {
            return i;
        }
    }
    return -1;
}

void freeLinkedList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 100; i++) {
        addNode(list, rand() % 1000);
    }
    int searchValue = rand() % 1000;
    int index = findNode(list, searchValue);
    if (index != -1) {
        printf("Node with value %d found at index %d\n", searchValue, index);
    } else {
        printf("Node with value %d not found\n", searchValue);
    }
    freeLinkedList(list);
    return 0;
}