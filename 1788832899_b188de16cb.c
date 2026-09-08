#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int count;
    int capacity;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(MAX * sizeof(Node));
    stack->count = 0;
    stack->capacity = MAX;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->count == stack->capacity) {
        stack->nodes = (Node*)realloc(stack->nodes, stack->capacity * 2 * sizeof(Node));
        stack->capacity *= 2;
    }
    stack->nodes[stack->count].value = value;
    stack->count++;
}

int pop(Stack* stack) {
    if (stack->count == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    stack->count--;
    return stack->nodes[stack->count].value;
}

void freeStack(Stack* stack) {
    free(stack->nodes);
    free(stack);
}

void shuffleArray(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = i + 1;
    }
    shuffleArray(arr, MAX);

    Stack* stack = createStack();
    for (int i = 0; i < MAX; i++) {
        push(stack, arr[i]);
    }

    while (stack->count > 0) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    freeStack(stack);
    return 0;
}