#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node **nodes;
    int size;
    int capacity;
} List;

List* createList() {
    List *list = (List*) malloc(sizeof(List));
    list->nodes = (Node**) malloc(sizeof(Node*) * SIZE);
    list->size = 0;
    list->capacity = SIZE;
    return list;
}

void addNode(List *list, Node *node) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node**) realloc(list->nodes, sizeof(Node*) * list->capacity);
    }
    list->nodes[list->size++] = node;
}

Node* createNode(int value) {
    Node *node = (Node*) malloc(sizeof(Node));
    node->value = value;
    return node;
}

void printList(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i]->value);
    }
    printf("\n");
}

void reverseList(List *list) {
    for (int i = 0; i < list->size / 2; i++) {
        Node *temp = list->nodes[i];
        list->nodes[i] = list->nodes[list->size - 1 - i];
        list->nodes[list->size - 1 - i] = temp;
    }
}

int main() {
    srand(time(NULL));
    List *list = createList();

    for (int i = 0; i < 10; i++) {
        Node *node = createNode(rand() % 100);
        addNode(list, node);
    }

    printf("Original List: ");
    printList(list);

    reverseList(list);

    printf("Reversed List: ");
    printList(list);

    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);

    return 0;
}