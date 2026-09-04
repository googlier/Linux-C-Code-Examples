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

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list, 10);

    for (int i = 0; i < 15; i++) {
        addNode(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    removeNode(&list, 5);

    printf("List after removing index 5: ");
    printList(&list);

    free(list.nodes);
    return 0;
}