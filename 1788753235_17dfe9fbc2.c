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
} List;

List* create_list() {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node*)malloc(10 * sizeof(Node));
    list->size = 0;
    list->capacity = 10;
    return list;
}

void add(List* list, int data) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].data = data;
    list->size++;
}

void destroy_list(List* list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    List* list = create_list();
    for (int i = 0; i < 20; i++) {
        add(list, rand() % 100);
    }
    printf("List elements: ");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
    destroy_list(list);
    return 0;
}