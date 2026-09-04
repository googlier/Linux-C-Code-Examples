#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} List;

void initList(List* list, int initialCapacity) {
    list->nodes = (Node**)malloc(initialCapacity * sizeof(Node*));
    list->size = 0;
    list->capacity = initialCapacity;
}

void addNode(List* list, Node* node) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node**)realloc(list->nodes, list->capacity * sizeof(Node*));
    }
    list->nodes[list->size++] = node;
}

Node* createNode(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i]->value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    List list;
    initList(&list, 2);

    for (int i = 0; i < 10; i++) {
        Node* node = createNode(rand() % 100);
        addNode(&list, node);
    }

    printList(&list);

    for (int i = 0; i < list.size; i++) {
        free(list.nodes[i]);
    }
    free(list.nodes);

    return 0;
}