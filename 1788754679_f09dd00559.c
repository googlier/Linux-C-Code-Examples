#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int count;
} Stack;

Stack* create_stack() {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->nodes = (Node*)malloc(10 * sizeof(Node));
    s->count = 0;
    return s;
}

void push(Stack *s, Node node) {
    if (s->count >= 10) {
        s->nodes = (Node*)realloc(s->nodes, 20 * sizeof(Node));
    }
    s->nodes[s->count++] = node;
}

Node pop(Stack *s) {
    if (s->count == 0) {
        Node node;
        node.data = -1;
        return node;
    }
    return s->nodes[--s->count];
}

int is_empty(Stack *s) {
    return s->count == 0;
}

void destroy_stack(Stack *s) {
    free(s->nodes);
    free(s);
}

int main() {
    srand(time(0));
    Stack *stack = create_stack();

    for (int i = 0; i < 10; i++) {
        Node node;
        node.data = rand() % 100;
        push(stack, node);
    }

    printf("Stack contents:\n");
    while (!is_empty(stack)) {
        Node node = pop(stack);
        printf("%d\n", node.data);
    }

    destroy_stack(stack);
    return 0;
}