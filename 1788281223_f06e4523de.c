#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char data[MAX_STRING_LENGTH];
    int size;
} StringStack;

StringStack* createStack() {
    StringStack* stack = (StringStack*)malloc(sizeof(StringStack));
    stack->size = 0;
    return stack;
}

int isEmpty(StringStack* stack) {
    return stack->size == 0;
}

void push(StringStack* stack, const char* str) {
    if (stack->size < MAX_STRING_LENGTH) {
        strncpy(stack->data + stack->size, str, MAX_STRING_LENGTH - stack->size - 1);
        stack->size += strlen(str) + 1;
    }
}

void pop(StringStack* stack) {
    if (!isEmpty(stack)) {
        stack->size = strcspn(stack->data, "\0");
    }
}

void printStack(StringStack* stack) {
    for (int i = stack->size - 1; i >= 0; i--) {
        printf("%c", stack->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    StringStack* stack = createStack();
    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            char* str = (char*)malloc(MAX_STRING_LENGTH);
            snprintf(str, MAX_STRING_LENGTH, "Operation %d", i);
            push(stack, str);
        } else {
            pop(stack);
        }
    }

    printStack(stack);

    free(stack);
    return 0;
}