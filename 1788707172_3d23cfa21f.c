#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box** items;
    int size;
    int capacity;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->items = (Box**)malloc(10 * sizeof(Box*));
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack* stack, Box* item) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->items = (Box**)realloc(stack->items, stack->capacity * sizeof(Box*));
    }
    stack->items[stack->size++] = item;
}

Box* pop(Stack* stack) {
    if (stack->size == 0) return NULL;
    return stack->items[--stack->size];
}

void destroyStack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->items[i]);
    }
    free(stack->items);
    free(stack);
}

int main() {
    srand(time(NULL));

    Stack* stack = createStack();

    for (int i = 0; i < 15; i++) {
        Box* box = (Box*)malloc(sizeof(Box));
        box->value = rand() % 100;
        push(stack, box);
    }

    while (stack->size > 0) {
        Box* box = pop(stack);
        printf("Popped value: %d\n", box->value);
        free(box);
    }

    destroyStack(stack);

    return 0;
}