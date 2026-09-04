#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(10 * sizeof(Node));
    list->size = 0;
    return list;
}

void addNode(LinkedList* list, int value) {
    if (list->size >= 10) {
        list->nodes = (Node*)realloc(list->nodes, 20 * sizeof(Node));
    }
    list->nodes[list->size].value = value;
    list->size++;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void reverseList(LinkedList* list) {
    for (int i = 0; i < list->size / 2; i++) {
        Node temp = list->nodes[i];
        list->nodes[i] = list->nodes[list->size - 1 - i];
        list->nodes[list->size - 1 - i] = temp;
    }
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        addNode(list, rand() % 100);
    }
    printf("Original List: ");
    printList(list);
    reverseList(list);
    printf("Reversed List: ");
    printList(list);
    free(list->nodes);
    free(list);
    return 0;
}