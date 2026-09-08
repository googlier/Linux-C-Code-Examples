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
    int value = temp->data;
    list->head = list->head->next;
    free(temp);
    return value;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    LinkedList list = {NULL};
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        push(&list, rand() % 100);
    }
    printf("Original List: ");
    printList(&list);
    for (int i = 0; i < SIZE; i++) {
        int value = pop(&list);
        printf("Popped Value: %d\n", value);
    }
    return 0;
}