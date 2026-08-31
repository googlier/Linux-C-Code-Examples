#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char data[MAX_STRING_LENGTH];
} String;

typedef struct {
    String** elements;
    int size;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (String**)malloc(sizeof(String*) * 10);
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack* stack, String* element) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (String**)realloc(stack->elements, sizeof(String*) * stack->capacity);
    }
    stack->elements[stack->size++] = element;
}

String* pop(Stack* stack) {
    if (stack->size == 0) {
        return NULL;
    }
    return stack->elements[--stack->size];
}

void free_stack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->elements[i]->data);
        free(stack->elements[i]);
    }
    free(stack->elements);
    free(stack);
}

int main() {
    Stack* stack = create_stack();
    String* str1 = (String*)malloc(sizeof(String));
    strcpy(str1->data, "Hello");
    push(stack, str1);

    String* str2 = (String*)malloc(sizeof(String));
    strcpy(str2->data, "World");
    push(stack, str2);

    String* popped = pop(stack);
    if (popped != NULL) {
        printf("Popped: %s\n", popped->data);
        free(popped->data);
        free(popped);
    }

    popped = pop(stack);
    if (popped != NULL) {
        printf("Popped: %s\n", popped->data);
        free(popped->data);
        free(popped);
    }

    free_stack(stack);
    return 0;
}