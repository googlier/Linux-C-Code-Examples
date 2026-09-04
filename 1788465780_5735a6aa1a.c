#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int number;
} Node;

typedef struct {
    Node* nodes;
    int count;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    list->count = 0;
    return list;
}

void addNode(LinkedList* list, int number) {
    if (list->count < ARRAY_SIZE) {
        list->nodes[list->count].number = number;
        list->count++;
    }
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].number);
    }
    printf("\n");
}

void destroyLinkedList(LinkedList* list) {
    free(list->nodes);
    free(list);
}

void bubbleSort(LinkedList* list) {
    for (int i = 0; i < list->count - 1; i++) {
        for (int j = 0; j < list->count - i - 1; j++) {
            if (list->nodes[j].number > list->nodes[j + 1].number) {
                Node temp = list->nodes[j];
                list->nodes[j] = list->nodes[j + 1];
                list->nodes[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addNode(list, rand() % 100);
    }
    printf("Original List: ");
    printList(list);
    bubbleSort(list);
    printf("Sorted List: ");
    printList(list);
    destroyLinkedList(list);
    return 0;
}