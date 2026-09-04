#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Stack;

Stack* stack_create() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->count = 0;
    return s;
}

void stack_push(Stack* s, int value) {
    if (s->count < ARRAY_SIZE) {
        s->data[s->count++] = value;
    }
}

int stack_pop(Stack* s) {
    if (s->count > 0) {
        return s->data[--s->count];
    }
    return -1; // Return -1 for underflow
}

int stack_is_empty(Stack* s) {
    return s->count == 0;
}

void print_stack(Stack* s) {
    printf("Stack: ");
    for (int i = s->count - 1; i >= 0; i--) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack* s = stack_create();

    for (int i = 0; i < 15; i++) {
        stack_push(s, rand() % 100);
    }

    print_stack(s);

    while (!stack_is_empty(s)) {
        printf("Popped: %d\n", stack_pop(s));
    }

    free(s);
    return 0;
}