#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int count;
} List;

void initList(List *list) {
    list->nodes = (Node *)malloc(ARRAY_SIZE * sizeof(Node));
    list->count = 0;
}

void append(List *list, int value) {
    if (list->count < ARRAY_SIZE) {
        list->nodes[list->count].data = value;
        list->count++;
    }
}

void printList(List *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List myList;
    initList(&myList);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&myList, rand() % 100);
    }

    printList(&myList);

    free(myList.nodes);

    return 0;
}