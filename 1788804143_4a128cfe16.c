#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int removeLast(LinkedList* list) {
    if (list->head == NULL) {
        return -1;
    }
    Node* current = list->head;
    Node* previous = NULL;
    while (current->next != NULL) {
        previous = current;
        current = current->next;
    }
    int value = current->data.value;
    if (previous == NULL) {
        list->head = NULL;
    } else {
        previous->next = NULL;
    }
    free(current);
    return value;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    list.head = NULL;

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printList(&list);

    for (int i = 0; i < 5; i++) {
        printf("Removed: %d\n", removeLast(&list));
    }

    printList(&list);

    return 0;
}