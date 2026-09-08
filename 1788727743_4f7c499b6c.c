#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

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
    int popped = temp->data;
    stack->top = temp->next;
    free(temp);
    return popped;
}

void sortStack(Stack* stack) {
    if (!isEmpty(stack)) {
        int temp = pop(stack);
        sortStack(stack);
        insertSorted(stack, temp);
    }
}

void insertSorted(Stack* stack, int item) {
    if (isEmpty(stack) || item > stack->top->data) {
        push(stack, item);
    } else {
        int temp = pop(stack);
        insertSorted(stack, item);
        push(stack, temp);
    }
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % MAX_NUM);
    }
    printf("Original Stack: ");
    Node* current = stack->top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
    sortStack(stack);
    printf("Sorted Stack: ");
    current = stack->top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
    return 0;
}