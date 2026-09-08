#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} List;

List* createList() {
    List *list = (List*)malloc(sizeof(List));
    list->elements = (Node*)malloc(sizeof(Node) * ARRAY_SIZE);
    list->size = 0;
    list->capacity = ARRAY_SIZE;
    return list;
}

void addElement(List *list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->elements = (Node*)realloc(list->elements, sizeof(Node) * list->capacity);
    }
    list->elements[list->size].value = value;
    list->size++;
}

void printList(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->elements[i].value);
    }
    printf("\n");
}

void freeList(List *list) {
    free(list->elements);
    free(list);
}

int main() {
    srand(time(NULL));
    List *list = createList();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(list, rand() % 100);
    }
    printList(list);
    freeList(list);
    return 0;
}