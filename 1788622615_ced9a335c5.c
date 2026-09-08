#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

void initStack(Stack *s) {
    s->size = 0;
}

int isEmpty(Stack *s) {
    return s->size == 0;
}

void push(Stack *s, int value) {
    if (s->size < MAX_SIZE) {
        s->data[s->size++] = value;
    }
}

int pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[--s->size];
    }
    return -1; // Error code for empty stack
}

void reverseString(char *str) {
    Stack s;
    initStack(&s);

    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        push(&s, str[i]);
    }

    for (int i = 0; i < len; i++) {
        str[i] = pop(&s);
    }
}

int main() {
    srand(time(NULL));
    char str[MAX_SIZE];
    int len = rand() % MAX_SIZE + 1;
    for (int i = 0; i < len; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[len] = '\0';

    reverseString(str);

    printf("Original string: %s\n", str);
    printf("Reversed string: %s\n", str);

    return 0;
}