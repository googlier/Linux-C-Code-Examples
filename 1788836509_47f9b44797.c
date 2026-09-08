#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(sizeof(Node) * SIZE);
    list->size = 0;
    return list;
}

void insertNode(LinkedList* list, int value) {
    if (list->size < SIZE) {
        list->nodes[list->size].value = value;
        list->size++;
    }
}

int removeNode(LinkedList* list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].value == value) {
            for (int j = i; j < list->size - 1; j++) {
                list->nodes[j] = list->nodes[j + 1];
            }
            list->size--;
            return 1;
        }
    }
    return 0;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();

    for (int i = 0; i < SIZE; i++) {
        insertNode(list, rand() % 100);
    }

    printList(list);

    removeNode(list, rand() % 100);

    printList(list);

    free(list->nodes);
    free(list);

    return 0;
}