#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} LinkedList;

void initLinkedList(LinkedList *list) {
    list->nodes = (Node *)malloc(ARRAY_SIZE * sizeof(Node));
    list->size = 0;
}

void addNode(LinkedList *list, int value) {
    if (list->size < ARRAY_SIZE) {
        list->nodes[list->size].data = value;
        list->size++;
    }
}

void sortLinkedList(LinkedList *list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->nodes[j].data > list->nodes[j + 1].data) {
                Node temp = list->nodes[j];
                list->nodes[j] = list->nodes[j + 1];
                list->nodes[j + 1] = temp;
            }
        }
    }
}

int searchLinkedList(LinkedList *list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].data == value) {
            return i;
        }
    }
    return -1;
}

void printLinkedList(LinkedList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addNode(&list, rand() % 100);
    }

    printf("Original List: ");
    printLinkedList(&list);

    sortLinkedList(&list);

    printf("Sorted List: ");
    printLinkedList(&list);

    int searchValue = rand() % 100;
    int index = searchLinkedList(&list, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    free(list.nodes);
    return 0;
}