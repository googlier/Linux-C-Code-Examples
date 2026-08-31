#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} LinkedList;

void initList(LinkedList* list) {
    list->nodes = (Node*)malloc(MAX_NUM * sizeof(Node));
    list->size = 0;
    list->capacity = MAX_NUM;
}

void addNode(LinkedList* list, int value) {
    if (list->size < list->capacity) {
        list->nodes[list->size].value = value;
        list->size++;
    }
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        addNode(&list, rand() % 100);
    }

    printList(&list);

    free(list.nodes);
    return 0;
}