#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Stack;

void stack_init(Stack *s) {
    s->data = (int *)malloc(MAX_SIZE * sizeof(int));
    s->size = 0;
}

void stack_push(Stack *s, int value) {
    if (s->size < MAX_SIZE) {
        s->data[s->size++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int stack_pop(Stack *s) {
    if (s->size > 0) {
        return s->data[--s->size];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int stack_is_empty(Stack *s) {
    return s->size == 0;
}

int main() {
    srand(time(NULL));
    Stack s;
    stack_init(&s);

    for (int i = 0; i < 15; i++) {
        stack_push(&s, rand() % 100);
    }

    printf("Popped elements: ");
    while (!stack_is_empty(&s)) {
        printf("%d ", stack_pop(&s));
    }
    printf("\n");

    free(s.data);
    return 0;
}