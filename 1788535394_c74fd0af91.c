#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[MAX];
    int size;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

int isFull(Stack *stack) {
    return stack->size == MAX;
}

void push(Stack *stack, Item item) {
    if (isFull(stack)) {
        printf("Stack overflow\n");
        return;
    }
    stack->items[stack->size++] = item;
}

Item pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        Item item = {0};
        return item;
    }
    return stack->items[--stack->size];
}

void printStack(Stack *stack) {
    for (int i = stack->size - 1; i >= 0; i--) {
        printf("%d ", stack->items[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        push(&stack, item);
    }

    printf("Stack: ");
    printStack(&stack);

    while (!isEmpty(&stack)) {
        Item item = pop(&stack);
        printf("Popped: %d\n", item.value);
    }

    return 0;
}