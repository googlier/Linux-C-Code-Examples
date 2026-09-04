#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int count;
} LinkedList;

LinkedList* createLinkedList(int size) {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->count = size;
    for (int i = 0; i < size; i++) {
        list->nodes[i].value = rand() % 100;
    }
    return list;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    LinkedList* list = createLinkedList(size);
    printList(list);
    free(list->nodes);
    free(list);
    return 0;
}