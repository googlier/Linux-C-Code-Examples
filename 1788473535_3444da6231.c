#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    list->size = 0;
    return list;
}

void addNode(LinkedList *list, int value) {
    if (list->size >= ARRAY_SIZE) {
        printf("List is full\n");
        return;
    }
    list->nodes[list->size].data = value;
    list->size++;
}

void printList(LinkedList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void deleteLinkedList(LinkedList *list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList *list = createLinkedList();
    for (int i = 0; i < 15; i++) {
        addNode(list, rand() % 100);
    }
    printList(list);
    deleteLinkedList(list);
    return 0;
}