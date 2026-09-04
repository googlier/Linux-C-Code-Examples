#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} Stack;

void initStack(Stack* stack) {
    stack->head = NULL;
    stack->size = 0;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->head;
    stack->head = newNode;
    stack->size++;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->head;
    int data = temp->data;
    stack->head = temp->next;
    free(temp);
    stack->size--;
    return data;
}

void displayStack(Stack* stack) {
    Node* current = stack->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack contents: ");
    displayStack(&stack);

    printf("Popped elements: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    printf("Remaining stack contents: ");
    displayStack(&stack);

    return 0;
}