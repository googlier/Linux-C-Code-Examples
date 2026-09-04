#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int count;
} List;

void initList(List* list) {
    list->nodes = (Node*)malloc(SIZE * sizeof(Node));
    list->count = 0;
}

void addNode(List* list, int value) {
    if (list->count < SIZE) {
        list->nodes[list->count].data = value;
        list->count++;
    }
}

int removeNode(List* list, int value) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].data == value) {
            for (int j = i; j < list->count - 1; j++) {
                list->nodes[j] = list->nodes[j + 1];
            }
            list->count--;
            return 1;
        }
    }
    return 0;
}

void printList(List* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    List list;
    initList(&list);

    for (int i = 0; i < 15; i++) {
        addNode(&list, rand() % 100);
    }

    printList(&list);

    removeNode(&list, 42);

    printList(&list);

    free(list.nodes);

    return 0;
}