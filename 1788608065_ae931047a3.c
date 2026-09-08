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

void append(LinkedList* list, int value) {
    if (list->size >= list->capacity) {
        list->capacity = list->capacity == 0 ? 1 : list->capacity * 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].value = value;
    list->size++;
}

void sort(LinkedList* list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->nodes[j].value > list->nodes[j + 1].value) {
                Node temp = list->nodes[j];
                list->nodes[j] = list->nodes[j + 1];
                list->nodes[j + 1] = temp;
            }
        }
    }
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void freeLinkedList(LinkedList* list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        append(list, rand() % 100);
    }
    sort(list);
    printList(list);
    freeLinkedList(list);
    return 0;
}