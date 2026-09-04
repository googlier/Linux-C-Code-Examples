#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

void push(Stack *stack, Item item) {
    if (stack->count < MAX_SIZE) {
        stack->items[stack->count++] = item;
    }
}

Item pop(Stack *stack) {
    if (stack->count > 0) {
        return stack->items[--stack->count];
    }
    Item emptyItem = {0};
    return emptyItem;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

int main() {
    Stack myStack;
    initStack(&myStack);

    Item item1 = {10};
    Item item2 = {20};

    push(&myStack, item1);
    push(&myStack, item2);

    Item poppedItem = pop(&myStack);
    printf("Popped item: %d\n", poppedItem.value);

    if (isEmpty(&myStack)) {
        printf("Stack is empty\n");
    } else {
        printf("Stack is not empty\n");
    }

    return 0;
}