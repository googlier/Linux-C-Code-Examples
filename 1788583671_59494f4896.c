#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        printf("List is empty\n");
        return -1;
    }
    Node* temp = list->head;
    int poppedValue = temp->data;
    list->head = temp->next;
    free(temp);
    return poppedValue;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < SIZE; i++) {
        push(&list, rand() % 100);
    }

    printf("Original list: ");
    printList(&list);

    int poppedValue = pop(&list);
    printf("Popped value: %d\n", poppedValue);

    printf("List after popping: ");
    printList(&list);

    return 0;
}