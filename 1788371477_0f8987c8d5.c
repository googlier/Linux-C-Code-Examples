#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void my_free(void* ptr) {
    free(ptr);
}

struct Node {
    int data;
    struct Node* next;
};

struct Stack {
    struct Node* top;
};

struct Stack* create_stack() {
    struct Stack* stack = my_malloc(sizeof(struct Stack));
    stack->top = NULL;
    return stack;
}

void push(struct Stack* stack, int data) {
    struct Node* new_node = my_malloc(sizeof(struct Node));
    new_node->data = data;
    new_node->next = stack->top;
    stack->top = new_node;
}

int pop(struct Stack* stack) {
    if (stack->top == NULL) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    struct Node* temp = stack->top;
    int data = temp->data;
    stack->top = temp->next;
    my_free(temp);
    return data;
}

void print_stack(struct Stack* stack) {
    struct Node* current = stack->top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    struct Stack* stack = create_stack();

    for (int i = 0; i < 10; i++) {
        int data = rand() % 100;
        push(stack, data);
    }

    printf("Stack contents: ");
    print_stack(stack);

    printf("Popped element: %d\n", pop(stack));

    printf("Stack contents after pop: ");
    print_stack(stack);

    my_free(stack);

    return 0;
}