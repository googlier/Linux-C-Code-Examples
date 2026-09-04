#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = list->head;
    int value = temp->value;
    list->head = temp->next;
    free(temp);
    return value;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    list.head = NULL;

    push(&list, 10);
    push(&list, 20);
    push(&list, 30);

    printf("Stack: ");
    printList(&list);

    printf("Popped: %d\n", pop(&list));

    printf("Stack after pop: ");
    printList(&list);

    return 0;
}