#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Stack;

Stack* create_stack() {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->count = 0;
    return s;
}

void push(Stack *s, int item) {
    if (s->count < SIZE) {
        s->data[s->count++] = item;
    }
}

int pop(Stack *s) {
    if (s->count > 0) {
        return s->data[--s->count];
    }
    return -1;
}

int is_empty(Stack *s) {
    return s->count == 0;
}

void destroy_stack(Stack *s) {
    free(s);
}

int main() {
    srand(time(NULL));
    Stack *stack = create_stack();
    int numbers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        numbers[i] = rand() % 100;
        push(stack, numbers[i]);
    }
    printf("Stack: ");
    while (!is_empty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    destroy_stack(stack);
    return 0;
}