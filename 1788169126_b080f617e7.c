#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(10 * sizeof(Node));
    list->size = 0;
    list->capacity = 10;
    return list;
}

void addNode(LinkedList* list, int data) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].data = data;
    list->size++;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void destroyLinkedList(LinkedList* list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 20; i++) {
        addNode(list, rand() % 100);
    }
    printList(list);
    destroyLinkedList(list);
    return 0;
}