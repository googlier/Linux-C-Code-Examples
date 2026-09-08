#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} ArrayList;

ArrayList* createArrayList() {
    ArrayList* list = (ArrayList*)malloc(sizeof(ArrayList));
    list->nodes = (Node*)malloc(4 * sizeof(Node));
    list->size = 0;
    list->capacity = 4;
    return list;
}

void add(ArrayList* list, int data) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].data = data;
    list->size++;
}

void printArrayList(ArrayList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void destroyArrayList(ArrayList* list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    ArrayList* list = createArrayList();
    for (int i = 0; i < 10; i++) {
        add(list, rand() % 100);
    }
    printArrayList(list);
    destroyArrayList(list);
    return 0;
}