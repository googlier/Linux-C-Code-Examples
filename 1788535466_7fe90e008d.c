#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node** nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList(int size) {
    LinkedList* list = malloc(sizeof(LinkedList));
    list->nodes = malloc(size * sizeof(Node*));
    list->size = size;
    for (int i = 0; i < size; i++) {
        list->nodes[i] = malloc(sizeof(Node));
        list->nodes[i]->value = rand() % 100;
    }
    return list;
}

void destroyLinkedList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);
}

void shuffleLinkedList(LinkedList* list) {
    for (int i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node* temp = list->nodes[i];
        list->nodes[i] = list->nodes[j];
        list->nodes[j] = temp;
    }
}

void printLinkedList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i]->value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = 10;
    LinkedList* list = createLinkedList(size);
    shuffleLinkedList(list);
    printLinkedList(list);
    destroyLinkedList(list);
    return 0;
}