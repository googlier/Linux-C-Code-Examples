```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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
        fprintf(stderr, "Stack is empty\n");
        exit(1);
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
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList stack;
    stack.head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack: ");
    display(&stack);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Popped: %d\n", pop(&stack));
    }

    return 0;
}
```