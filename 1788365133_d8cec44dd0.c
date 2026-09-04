#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} LinkedList;

void init(LinkedList* list) {
    list->nodes = (Node*)malloc(MAX * sizeof(Node));
    list->size = 0;
    list->capacity = MAX;
}

void add(LinkedList* list, int value) {
    if (list->size < list->capacity) {
        list->nodes[list->size].value = value;
        list->size++;
    } else {
        printf("List is full\n");
    }
}

int search(LinkedList* list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].value == value) {
            return i;
        }
    }
    return -1;
}

void destroy(LinkedList* list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));

    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        add(&list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = search(&list, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    destroy(&list);

    return 0;
}