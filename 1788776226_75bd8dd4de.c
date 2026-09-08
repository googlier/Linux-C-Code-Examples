#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
} Item;

typedef struct {
    Item items[100];
    int size;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
}

void push(Stack *stack, Item item) {
    if (stack->size < 100) {
        stack->items[stack->size++] = item;
    }
}

Item pop(Stack *stack) {
    if (stack->size > 0) {
        return stack->items[--stack->size];
    }
    Item emptyItem = {0};
    return emptyItem;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

int main() {
    Stack stack;
    initStack(&stack);

    Item item1 = {42};
    push(&stack, item1);

    Item item2 = {17};
    push(&stack, item2);

    printf("Popped item: %d\n", pop(&stack).data);

    if (isEmpty(&stack)) {
        printf("Stack is empty\n");
    } else {
        printf("Stack is not empty\n");
    }

    return 0;
}