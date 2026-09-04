#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = NULL;
    list->size = 0;
    list->capacity = 0;
    return list;
}

void addNode(LinkedList* list, int value) {
    if (list->size == list->capacity) {
        list->capacity = list->capacity == 0 ? 1 : list->capacity * 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].value = value;
    list->size++;
}

void freeLinkedList(LinkedList* list) {
    free(list->nodes);
    free(list);
}

void* reverseLinkedList(LinkedList* list) {
    Node* newNodes = (Node*)malloc(list->size * sizeof(Node));
    for (int i = 0; i < list->size; i++) {
        newNodes[i] = list->nodes[list->size - 1 - i];
    }
    free(list->nodes);
    list->nodes = newNodes;
    return list;
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        addNode(list, rand() % 100);
    }
    printf("Original list: ");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
    list = (LinkedList*)reverseLinkedList(list);
    printf("Reversed list: ");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
    freeLinkedList(list);
    return 0;
}