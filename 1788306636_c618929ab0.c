#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct Node {
    char data[MAX_LEN];
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

void push(Stack* stack, char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = stack->top;
    stack->top = newNode;
}

void pop(Stack* stack) {
    if (stack->top == NULL) return;
    Node* temp = stack->top;
    stack->top = stack->top->next;
    free(temp);
}

void displayStack(Stack* stack) {
    Node* current = stack->top;
    while (current != NULL) {
        printf("%s ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack stack;
    stack.top = NULL;

    for (int i = 0; i < 10; i++) {
        char data[MAX_LEN];
        snprintf(data, sizeof(data), "Element %d", rand() % 100);
        push(&stack, data);
    }

    printf("Stack elements: ");
    displayStack(&stack);

    for (int i = 0; i < 5; i++) {
        pop(&stack);
    }

    printf("Stack after popping 5 elements: ");
    displayStack(&stack);

    return 0;
}