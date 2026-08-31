#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->tail = NULL;
}

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
        list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

int removeAt(LinkedList* list, int index) {
    if (index < 0 || list->head == NULL) return -1;

    Node* current = list->head;
    Node* previous = NULL;

    if (index == 0) {
        int value = list->head->data;
        list->head = list->head->next;
        if (list->head == NULL) list->tail = NULL;
        free(current);
        return value;
    }

    for (int i = 0; i < index; i++) {
        if (current->next == NULL) return -1;
        previous = current;
        current = current->next;
    }

    previous->next = current->next;
    if (current->next == NULL) list->tail = previous;
    int value = current->data;
    free(current);
    return value;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int indexToRemove = rand() % ARRAY_SIZE;
    int removedValue = removeAt(&list, indexToRemove);

    printf("Removed value at index %d: %d\n", indexToRemove, removedValue);

    printf("Updated List: ");
    printList(&list);

    return 0;
}