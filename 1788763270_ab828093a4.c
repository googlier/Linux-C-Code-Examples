#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node** nodes;
    int size;
} List;

List* createList() {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node**)malloc(ARRAY_SIZE * sizeof(Node*));
    list->size = 0;
    return list;
}

void addNode(List* list, int data) {
    if (list->size < ARRAY_SIZE) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = data;
        list->nodes[list->size++] = node;
    }
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i]->data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List* list = createList();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addNode(list, rand() % 100);
    }
    printList(list);
    return 0;
}