#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Element;

typedef struct {
    Element *elements;
    int top;
} Stack;

Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Element*)malloc(SIZE * sizeof(Element));
    stack->top = -1;
    return stack;
}

void push(Stack *stack, Element element) {
    if (stack->top >= SIZE - 1) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack->elements[++stack->top] = element;
}

Element pop(Stack *stack) {
    if (stack->top < 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    return stack->elements[stack->top--];
}

int main() {
    srand(time(0));
    Stack *stack = createStack();
    for (int i = 0; i < 10; i++) {
        Element element = {rand() % 100};
        push(stack, element);
    }
    printf("Popped elements: ");
    while (stack->top >= 0) {
        Element element = pop(stack);
        printf("%d ", element.data);
    }
    printf("\n");
    free(stack->elements);
    free(stack);
    return 0;
}