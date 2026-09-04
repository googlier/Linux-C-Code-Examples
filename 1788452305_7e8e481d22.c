#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} List;

void initList(List *list, int capacity) {
    list->nodes = (Node *)malloc(capacity * sizeof(Node));
    list->size = 0;
}

void addNode(List *list, int data) {
    list->nodes[list->size].data = data;
    list->size++;
}

void shuffleList(List *list) {
    srand(time(NULL));
    for (int i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node temp = list->nodes[i];
        list->nodes[i] = list->nodes[j];
        list->nodes[j] = temp;
    }
}

void printList(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    List myList;
    initList(&myList, 10);
    addNode(&myList, 1);
    addNode(&myList, 2);
    addNode(&myList, 3);
    addNode(&myList, 4);
    addNode(&myList, 5);
    addNode(&myList, 6);
    addNode(&myList, 7);
    addNode(&myList, 8);
    addNode(&myList, 9);
    addNode(&myList, 10);
    shuffleList(&myList);
    printList(&myList);
    return 0;
}