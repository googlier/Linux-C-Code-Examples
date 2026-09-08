#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList(int size) {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->size = size;
    return list;
}

void insertNode(LinkedList* list, int index, int value) {
    for (int i = list->size - 1; i > index; i--) {
        list->nodes[i] = list->nodes[i - 1];
    }
    list->nodes[index].value = value;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    LinkedList* list = createLinkedList(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        list->nodes[i].value = rand() % 100;
    }

    printf("Original List: ");
    printList(list);

    int index = rand() % ARRAY_SIZE;
    int value = rand() % 100;

    insertNode(list, index, value);

    printf("List after inserting %d at index %d: ", value, index);
    printList(list);

    free(list->nodes);
    free(list);

    return 0;
}