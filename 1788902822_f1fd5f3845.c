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

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

void push(Stack *stack, Item item) {
    if (stack->count < MAX_SIZE) {
        stack->items[stack->count++] = item;
    }
}

Item pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->items[--stack->count];
    }
    Item emptyItem = {0};
    return emptyItem;
}

void display(Stack *stack) {
    for (int i = stack->count - 1; i >= 0; i--) {
        printf("%d ", stack->items[i].value);
    }
    printf("\n");
}

int main() {
    Stack stack;
    initStack(&stack);

    Item items[] = {{10}, {20}, {30}, {40}, {50}};
    int numItems = sizeof(items) / sizeof(items[0]);

    for (int i = 0; i < numItems; i++) {
        push(&stack, items[i]);
    }

    printf("Stack: ");
    display(&stack);

    printf("Popped item: %d\n", pop(&stack).value);

    printf("Stack after pop: ");
    display(&stack);

    return 0;
}