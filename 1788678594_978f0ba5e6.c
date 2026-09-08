#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int count;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(sizeof(Node) * 10);
    list->count = 0;
    return list;
}

void addNode(LinkedList *list, int value) {
    if (list->count < 10) {
        list->nodes[list->count].value = value;
        list->count++;
    }
}

void printList(LinkedList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void destroyLinkedList(LinkedList *list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList *list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        addNode(list, rand() % 100);
    }
    printList(list);
    destroyLinkedList(list);
    return 0;
}