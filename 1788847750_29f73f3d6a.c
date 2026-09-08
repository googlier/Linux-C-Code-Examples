#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

typedef struct {
    int size;
    char** items;
} Stack;

Stack* create_stack(int size) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = size;
    stack->items = (char**)malloc(size * sizeof(char*));
    return stack;
}

void push(Stack* stack, char* item) {
    stack->items[stack->size++] = item;
}

char* pop(Stack* stack) {
    if (stack->size == 0) return NULL;
    return stack->items[--stack->size];
}

int is_empty(Stack* stack) {
    return stack->size == 0;
}

void free_stack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->items[i]);
    }
    free(stack->items);
    free(stack);
}

void reverse_string(char* str) {
    int length = strlen(str);
    Stack* stack = create_stack(length);
    for (int i = 0; i < length; i++) {
        push(stack, &str[i]);
    }
    for (int i = 0; i < length; i++) {
        str[i] = *(pop(stack));
    }
    free_stack(stack);
}

int main() {
    char str[MAX_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_LEN, stdin);
    str[strcspn(str, "\n")] = '\0';
    reverse_string(str);
    printf("Reversed string: %s\n", str);
    return 0;
}