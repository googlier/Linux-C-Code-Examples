#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->head = NULL;
    stack->count = 0;
    return stack;
}

void push(Stack* stack, int item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = stack->head;
    stack->head = newNode;
    stack->count++;
}

int pop(Stack* stack) {
    if (stack->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->head;
    int item = temp->data;
    stack->head = temp->next;
    free(temp);
    stack->count--;
    return item;
}

int isEmpty(Stack* stack) {
    return stack->head == NULL;
}

void printStack(Stack* stack) {
    Node* temp = stack->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    printf("Stack elements: ");
    printStack(stack);
    while (!isEmpty(stack)) {
        printf("Popped: %d\n", pop(stack));
    }
    free(stack);
    return 0;
}