#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} LinkedList;

void initList(LinkedList *list, int size) {
    list->nodes = (Node *)malloc(size * sizeof(Node));
    list->size = size;
}

void insert(LinkedList *list, int index, int value) {
    if (index < 0 || index > list->size) return;
    for (int i = list->size; i > index; i--) {
        list->nodes[i] = list->nodes[i - 1];
    }
    list->nodes[index].data = value;
    list->size++;
}

void removeNode(LinkedList *list, int index) {
    if (index < 0 || index >= list->size) return;
    for (int i = index; i < list->size - 1; i++) {
        list->nodes[i] = list->nodes[i + 1];
    }
    list->size--;
}

void freeList(LinkedList *list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list, 10);

    for (int i = 0; i < list.size; i++) {
        insert(&list, i, rand() % 100);
    }

    for (int i = 0; i < list.size / 2; i++) {
        removeNode(&list, i);
    }

    for (int i = 0; i < list.size; i++) {
        printf("%d ", list.nodes[i].data);
    }

    freeList(&list);
    return 0;
}