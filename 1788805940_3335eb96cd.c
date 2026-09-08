#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
    int top;
} Stack;

Stack* create_stack(int capacity) {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->array = (Array*)malloc(capacity * sizeof(Array));
    stack->top = -1;
    return stack;
}

void push(Stack *stack, Array *item) {
    stack->array[++stack->top] = *item;
}

Array* pop(Stack *stack) {
    if (stack->top == -1) {
        printf("Stack is empty\n");
        return NULL;
    }
    return &stack->array[stack->top--];
}

void delete_stack(Stack *stack) {
    free(stack->array);
    free(stack);
}

int main() {
    int capacity = 10;
    Stack *stack = create_stack(capacity);

    Array arr1 = {.data = (int*)malloc(3 * sizeof(int)), .size = 3};
    arr1.data[0] = 1;
    arr1.data[1] = 2;
    arr1.data[2] = 3;
    push(stack, &arr1);

    Array arr2 = {.data = (int*)malloc(3 * sizeof(int)), .size = 3};
    arr2.data[0] = 4;
    arr2.data[1] = 5;
    arr2.data[2] = 6;
    push(stack, &arr2);

    Array *popped = pop(stack);
    if (popped != NULL) {
        printf("Popped array: ");
        for (int i = 0; i < popped->size; i++) {
            printf("%d ", popped->data[i]);
        }
        printf("\n");
    }

    delete_stack(stack);

    return 0;
}