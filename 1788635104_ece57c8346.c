#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* data;
    int size;
} Stack;

Stack* createStack(int size) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (int*)malloc(size * sizeof(int));
    stack->size = 0;
    return stack;
}

void push(Stack* stack, int item) {
    stack->data[stack->size++] = item;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->data[--stack->size];
}

int isFull(Stack* stack) {
    return stack->size == stack->size;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void destroyStack(Stack* stack) {
    free(stack->data);
    free(stack);
}

void shuffleArray(int* array, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int array[ARRAY_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    Stack* stack = createStack(ARRAY_SIZE);

    shuffleArray(array, ARRAY_SIZE);
    printf("Shuffled Array: ");
    printArray(array, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(stack, array[i]);
    }

    printf("Stack Contents: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    destroyStack(stack);
    return 0;
}