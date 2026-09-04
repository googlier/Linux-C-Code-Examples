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

void list_init(List* list, int capacity) {
    list->nodes = (Node*)malloc(capacity * sizeof(Node));
    list->size = 0;
    list->capacity = capacity;
}

void list_add(List* list, int data) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].data = data;
    list->size++;
}

int list_get(List* list, int index) {
    if (index >= list->size) {
        fprintf(stderr, "Index out of bounds\n");
        exit(1);
    }
    return list->nodes[index].data;
}

void list_free(List* list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));

    List list;
    list_init(&list, 10);

    for (int i = 0; i < 15; i++) {
        list_add(&list, rand() % 100);
    }

    for (int i = 0; i < 15; i++) {
        printf("%d ", list_get(&list, i));
    }
    printf("\n");

    list_free(&list);
    return 0;
}