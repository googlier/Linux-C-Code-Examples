#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == NULL;
}

void push(Stack* stack, int item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = stack->top;
    stack->top = temp;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int item = temp->data;
    stack->top = temp->next;
    free(temp);
    return item;
}

void deleteStack(Stack* stack) {
    Node* temp;
    while (!isEmpty(stack)) {
        temp = stack->top;
        stack->top = temp->next;
        free(temp);
    }
    free(stack);
}

int main() {
    srand(time(0));
    int choice, item;
    Stack* stack = createStack();

    while (1) {
        printf("\n1. Push\n2. Pop\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter item to push: ");
                scanf("%d", &item);
                push(stack, item);
                break;
            case 2:
                item = pop(stack);
                if (item != -1) {
                    printf("Popped item: %d\n", item);
                }
                break;
            case 3:
                deleteStack(stack);
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}