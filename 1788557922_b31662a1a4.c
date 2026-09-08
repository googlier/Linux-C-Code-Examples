#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
    int top;
} Stack;

Stack* create_stack(int size) {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->data = (int*)malloc(size * sizeof(int));
    s->size = size;
    s->top = -1;
    return s;
}

void push(Stack *s, int value) {
    if (s->top >= s->size - 1) {
        printf("Stack Overflow\n");
        exit(1);
    }
    s->data[++s->top] = value;
}

int pop(Stack *s) {
    if (s->top < 0) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return s->data[s->top--];
}

void destroy_stack(Stack *s) {
    free(s->data);
    free(s);
}

int main() {
    srand(time(0));
    int num_elements = rand() % MAX_NUM + 1;
    Stack *stack = create_stack(num_elements);

    printf("Pushing elements onto stack:\n");
    for (int i = 0; i < num_elements; i++) {
        int value = rand() % 100;
        push(stack, value);
        printf("%d ", value);
    }
    printf("\n");

    printf("Popping elements from stack:\n");
    for (int i = 0; i < num_elements; i++) {
        int value = pop(stack);
        printf("%d ", value);
    }
    printf("\n");

    destroy_stack(stack);
    return 0;
}