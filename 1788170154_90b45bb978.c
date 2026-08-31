#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = NULL;
    stack->size = 0;
    return stack;
}

void push(Stack* stack, int data) {
    stack->nodes = (Node*)realloc(stack->nodes, (stack->size + 1) * sizeof(Node));
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    int data = stack->nodes[stack->size - 1].data;
    stack->nodes = (Node*)realloc(stack->nodes, stack->size * sizeof(Node));
    stack->size--;
    return data;
}

void destroyStack(Stack* stack) {
    free(stack->nodes);
    free(stack);
}

void shuffle(int array[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int array[] = {1, 2, 3, 4, 5};
    int n = sizeof(array) / sizeof(array[0]);
    shuffle(array, n);
    Stack* stack = createStack();
    for (int i = 0; i < n; i++) {
        push(stack, array[i]);
    }
    printf("Shuffled and popped elements:\n");
    while (stack->size > 0) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    destroyStack(stack);
    return 0;
}