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

void reverseLinkedList(LinkedList* list) {
    for (int i = 0; i < list->size / 2; i++) {
        Node temp = list->nodes[i];
        list->nodes[i] = list->nodes[list->size - 1 - i];
        list->nodes[list->size - 1 - i] = temp;
    }
}

void printLinkedList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        addNode(list, rand() % 100);
    }
    printf("Original List: ");
    printLinkedList(list);
    reverseLinkedList(list);
    printf("Reversed List: ");
    printLinkedList(list);
    free(list->nodes);
    free(list);
    return 0;
}