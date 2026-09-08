#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} List;

void initList(List* list, int size) {
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->size = size;
}

void addNode(List* list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].data == 0) {
            list->nodes[i].data = value;
            break;
        }
    }
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void freeList(List* list) {
    free(list->nodes);
}

int main() {
    srand(time(0));
    List list;
    initList(&list, SIZE);

    for (int i = 0; i < SIZE; i++) {
        addNode(&list, rand() % 100);
    }

    printList(&list);

    freeList(&list);

    return 0;
}