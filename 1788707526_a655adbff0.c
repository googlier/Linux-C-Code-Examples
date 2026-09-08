#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} LinkedList;

void init(LinkedList *list, int initialCapacity) {
    list->nodes = (Node *)malloc(initialCapacity * sizeof(Node));
    list->size = 0;
    list->capacity = initialCapacity;
}

void add(LinkedList *list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node *)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].value = value;
    list->size++;
}

int get(LinkedList *list, int index) {
    if (index >= 0 && index < list->size) {
        return list->nodes[index].value;
    }
    return -1; // Error value
}

void freeList(LinkedList *list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    LinkedList list;
    init(&list, 5);

    for (int i = 0; i < 10; i++) {
        add(&list, rand() % 100);
    }

    printf("List values: ");
    for (int i = 0; i < list.size; i++) {
        printf("%d ", get(&list, i));
    }
    printf("\n");

    freeList(&list);
    return 0;
}