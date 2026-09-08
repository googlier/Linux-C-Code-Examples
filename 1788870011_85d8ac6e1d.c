#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int count;
} LinkedList;

LinkedList *createLinkedList() {
    LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
    list->nodes = (Node *)malloc(SIZE * sizeof(Node));
    list->count = 0;
    return list;
}

void addNode(LinkedList *list, int value) {
    if (list->count < SIZE) {
        list->nodes[list->count].value = value;
        list->count++;
    }
}

void printList(LinkedList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void destroyLinkedList(LinkedList *list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(0));
    LinkedList *list = createLinkedList();
    for (int i = 0; i < SIZE; i++) {
        addNode(list, rand() % 100);
    }
    printList(list);
    destroyLinkedList(list);
    return 0;
}