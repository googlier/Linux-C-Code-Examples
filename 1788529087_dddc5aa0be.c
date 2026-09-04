#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Element;

typedef struct {
    Element *elements;
    int size;
} Stack;

Stack* createStack(int size) {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Element*)malloc(size * sizeof(Element));
    stack->size = 0;
    return stack;
}

void push(Stack *stack, int data) {
    stack->elements[stack->size].data = data;
    stack->size++;
}

int pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    stack->size--;
    return stack->elements[stack->size].data;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void freeStack(Stack *stack) {
    free(stack->elements);
    free(stack);
}

void shuffle(int *array, int size) {
    srand(time(0));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i + 1;
    }
    shuffle(array, ARRAY_SIZE);

    Stack *stack = createStack(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(stack, array[i]);
    }

    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    freeStack(stack);
    return 0;
}