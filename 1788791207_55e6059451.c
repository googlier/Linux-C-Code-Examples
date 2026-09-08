#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int value;
} Element;

typedef struct {
    Element* elements;
    int size;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Element*)malloc(capacity * sizeof(Element));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int isFull(Stack* stack) {
    return stack->size == stack->capacity;
}

void push(Stack* stack, Element element) {
    if (isFull(stack)) {
        stack->capacity *= 2;
        stack->elements = (Element*)realloc(stack->elements, stack->capacity * sizeof(Element));
    }
    stack->elements[stack->size++] = element;
}

Element pop(Stack* stack) {
    if (isEmpty(stack)) {
        Element emptyElement = {0};
        return emptyElement;
    }
    return stack->elements[--stack->size];
}

void destroyStack(Stack* stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack(5);
    int randomValue = rand() % 100;

    Element element = {randomValue};
    push(stack, element);

    Element poppedElement = pop(stack);
    printf("Popped element value: %d\n", poppedElement.value);

    destroyStack(stack);
    return 0;
}