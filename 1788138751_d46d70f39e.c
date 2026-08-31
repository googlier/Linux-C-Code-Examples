```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* array;
    int size;
} Array;

typedef struct {
    Array* data;
    int capacity;
    int top;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (Array*)malloc(sizeof(Array));
    stack->data->array = (int*)malloc(capacity * sizeof(int));
    stack->data->size = capacity;
    stack->capacity = capacity;
    stack->top = -1;
    return stack;
}

void push(Stack* stack, int item) {
    if (stack->top >= stack->capacity - 1) {
        printf("Stack Overflow\n");
    } else {
        stack->top++;
        stack->data->array[stack->top] = item;
    }
}

int pop(Stack* stack) {
    if (stack->top < 0) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        int item = stack->data->array[stack->top];
        stack->top--;
        return item;
    }
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

void shuffleArray(int* array, int size) {
    srand(time(0));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Array* array = (Array*)malloc(sizeof(Array));
    array->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    array->size = ARRAY_SIZE;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->array[i] = i + 1;
    }

    shuffleArray(array->array, ARRAY_SIZE);

    Stack* stack = createStack(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(stack, array->array[i]);
    }

    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }

    free(array->array);
    free(array);
    free(stack->data->array);
    free(stack->data);
    free(stack);

    return 0;
}
```