#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        return -1;
    }
    Node* temp = list->head;
    int data = temp->data;
    list->head = temp->next;
    free(temp);
    return data;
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

    printf("Original List: ");
    printList(&list);

    for (int i = 0; i < SIZE / 2; i++) {
        int data = pop(&list);
        printf("Popped: %d\n", data);
    }

    printf("Remaining List: ");
    printList(&list);

    return 0;
}