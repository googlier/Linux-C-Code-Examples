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

void initList(List* list, int capacity) {
    list->nodes = (Node*)malloc(capacity * sizeof(Node));
    list->size = 0;
    list->capacity = capacity;
}

void freeList(List* list) {
    free(list->nodes);
}

void addNode(List* list, int data) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].data = data;
    list->size++;
}

void removeNode(List* list, int index) {
    if (index < 0 || index >= list->size) return;
    for (int i = index; i < list->size - 1; i++) {
        list->nodes[i] = list->nodes[i + 1];
    }
    list->size--;
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list, 5);

    for (int i = 0; i < 10; i++) {
        addNode(&list, rand() % 100);
    }

    printf("List before removal:\n");
    for (int i = 0; i < list.size; i++) {
        printf("%d ", list.nodes[i].data);
    }
    printf("\n");

    removeNode(&list, rand() % list.size);

    printf("List after removal:\n");
    for (int i = 0; i < list.size; i++) {
        printf("%d ", list.nodes[i].data);
    }
    printf("\n");

    freeList(&list);

    return 0;
}