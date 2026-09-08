#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(sizeof(Node) * ARRAY_SIZE);
    list->size = 0;
    return list;
}

void insertNode(LinkedList *list, int value) {
    if (list->size >= ARRAY_SIZE) {
        printf("List is full\n");
        return;
    }
    list->nodes[list->size].data = value;
    list->size++;
}

void displayList(LinkedList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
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

    for (int i = 0; i < 15; i++) {
        insertNode(list, rand() % 100);
    }

    displayList(list);

    destroyLinkedList(list);

    return 0;
}