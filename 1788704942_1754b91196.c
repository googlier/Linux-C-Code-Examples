#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    list->size = 0;
}

void insertNode(LinkedList* list, int value) {
    if (list->size >= ARRAY_SIZE) {
        printf("List is full!\n");
        return;
    }
    list->nodes[list->size].value = value;
    list->size++;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 50; i++) {
        insertNode(&list, rand() % 100);
    }

    printf("Random numbers in the linked list:\n");
    for (int i = 0; i < list.size; i++) {
        printf("%d ", list.nodes[i].value);
    }
    printf("\n");

    free(list.nodes);
    return 0;
}