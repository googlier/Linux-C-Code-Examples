#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char data[MAX_LENGTH];
} String;

typedef struct {
    String *value;
    int size;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->value = (String*)malloc(sizeof(String));
    stack->size = 0;
    return stack;
}

void push(Stack *stack, String *item) {
    stack->value = (String*)realloc(stack->value, (stack->size + 1) * sizeof(String));
    stack->value[stack->size++] = *item;
}

String* pop(Stack *stack) {
    if (stack->size == 0) {
        return NULL;
    }
    String *item = &stack->value[--stack->size];
    return item;
}

void free_stack(Stack *stack) {
    free(stack->value);
    free(stack);
}

int main() {
    Stack *stack = create_stack();

    String item1 = {"Hello"};
    String item2 = {"World"};

    push(stack, &item1);
    push(stack, &item2);

    String *item = pop(stack);
    if (item != NULL) {
        printf("Popped: %s\n", item->data);
    }

    item = pop(stack);
    if (item != NULL) {
        printf("Popped: %s\n", item->data);
    }

    free_stack(stack);
    return 0;
}