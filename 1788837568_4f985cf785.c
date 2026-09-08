#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(SIZE * sizeof(Node));
    list->size = 0;
    return list;
}

void addNode(LinkedList *list, int value) {
    if (list->size < SIZE) {
        list->nodes[list->size].value = value;
        list->size++;
    }
}

void printList(LinkedList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void destroyLinkedList(LinkedList *list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList *list = createLinkedList();
    for (int i = 0; i < 5; i++) {
        addNode(list, rand() % 100);
    }
    printList(list);
    destroyLinkedList(list);
    return 0;
}