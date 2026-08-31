```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    int size;
    char** items;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    stack->items = (char**)malloc(MAX_LENGTH * sizeof(char*));
    return stack;
}

void push(Stack* stack, char* item) {
    if (stack->size < MAX_LENGTH) {
        stack->items[stack->size++] = strdup(item);
    } else {
        printf("Stack overflow\n");
    }
}

char* pop(Stack* stack) {
    if (stack->size > 0) {
        return stack->items[--stack->size];
    } else {
        printf("Stack underflow\n");
        return NULL;
    }
}

void freeStack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->items[i]);
    }
    free(stack->items);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();

    char items[MAX_LENGTH][MAX_LENGTH];
    for (int i = 0; i < 5; i++) {
        snprintf(items[i], MAX_LENGTH, "Item %d", i);
        push(stack, items[i]);
    }

    for (int i = 0; i < 5; i++) {
        char* item = pop(stack);
        if (item != NULL) {
            printf("Popped: %s\n", item);
            free(item);
        }
    }

    freeStack(stack);
    return 0;
}
```