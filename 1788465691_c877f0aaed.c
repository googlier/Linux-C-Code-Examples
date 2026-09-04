#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} Array;

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

void freeArray(Array *arr) {
    free(arr->data);
}

void initLinkedList(LinkedList *list) {
    list->head = NULL;
}

void insertAtHead(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void freeLinkedList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
}

void arrayToList(Array *arr, LinkedList *list) {
    for (int i = 0; i < arr->size; i++) {
        insertAtHead(list, arr->data[i]);
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    LinkedList list;
    int size = 5;

    initArray(&arr, size);
    fillArray(&arr);

    initLinkedList(&list);
    arrayToList(&arr, &list);

    Node *current = list.head;
    printf("Array to Linked List: ");
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");

    freeArray(&arr);
    freeLinkedList(&list);

    return 0;
}