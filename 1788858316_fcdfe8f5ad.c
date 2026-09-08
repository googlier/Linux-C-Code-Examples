#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        return -1;
    }
    Node* temp = list->head;
    int value = temp->data;
    list->head = temp->next;
    free(temp);
    return value;
}

void display(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    list.head = NULL;

    push(&list, 3);
    push(&list, 2);
    push(&list, 1);

    display(&list);

    int popped = pop(&list);
    printf("Popped element: %d\n", popped);

    display(&list);

    return 0;
}