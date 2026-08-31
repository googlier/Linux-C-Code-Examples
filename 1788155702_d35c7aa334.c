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

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == NULL;
}

void push(Stack* stack, char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = stack->top;
    stack->top = newNode;
}

char* pop(Stack* stack) {
    if (isEmpty(stack)) {
        return NULL;
    }
    Node* temp = stack->top;
    stack->top = stack->top->next;
    char* data = (char*)malloc(MAX_LEN * sizeof(char));
    strcpy(data, temp->data);
    free(temp);
    return data;
}

int main() {
    Stack* stack = createStack();
    srand(time(0));

    int numOperations = rand() % 10 + 5;
    for (int i = 0; i < numOperations; i++) {
        if (rand() % 2 == 0) {
            char data[MAX_LEN];
            snprintf(data, MAX_LEN, "Operation %d", i);
            push(stack, data);
        } else {
            char* data = pop(stack);
            if (data != NULL) {
                printf("Popped: %s\n", data);
                free(data);
            }
        }
    }

    return 0;
}