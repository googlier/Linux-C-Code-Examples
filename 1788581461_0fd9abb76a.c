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

void insertNode(LinkedList* list, Node* node) {
    if (list->size < ARRAY_SIZE) {
        list->nodes[list->size++] = node;
    }
}

Node* createNode(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i]->value);
    }
    printf("\n");
}

void destroyList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(0));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        Node* node = createNode(rand() % 1000);
        insertNode(list, node);
    }
    printList(list);
    destroyList(list);
    return 0;
}