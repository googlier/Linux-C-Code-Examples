#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void push(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList *list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    Node *temp = list->head;
    int value = temp->data;
    list->head = temp->next;
    free(temp);
    return value;
}

int main() {
    LinkedList list;
    list.head = NULL;

    push(&list, 10);
    push(&list, 20);
    push(&list, 30);

    printf("Popped: %d\n", pop(&list));
    printf("Popped: %d\n", pop(&list));
    printf("Popped: %d\n", pop(&list));
    printf("Popped: %d\n", pop(&list));

    return 0;
}