#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = stack->top;
    stack->top = newNode;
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

void solveProblem() {
    srand(time(0));
    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    Stack* stack = createStack();
    for (int i = 0; i < MAX; i++) {
        if (isEmpty(stack) || arr[i] < stack->top->data) {
            push(stack, arr[i]);
        } else {
            int temp = arr[i];
            while (!isEmpty(stack) && arr[i] < stack->top->data) {
                arr[i] = pop(stack);
            }
            push(stack, temp);
        }
    }

    printf("Sorted Array: ");
    for (int i = MAX - 1; i >= 0; i--) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    solveProblem();
    return 0;
}