#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    Node* temp = stack->top;
    int popped = temp->data;
    stack->top = temp->next;
    free(temp);
    return popped;
}

int isPalindrome(int num) {
    Stack stack;
    stack.top = NULL;
    int reversed = 0, original = num;
    while (num > 0) {
        push(&stack, num % 10);
        num /= 10;
    }
    while (stack.top != NULL) {
        reversed = reversed * 10 + pop(&stack);
    }
    return original == reversed;
}

int main() {
    srand(time(NULL));
    int num = rand() % 10000;
    if (isPalindrome(num)) {
        printf("The number %d is a palindrome\n", num);
    } else {
        printf("The number %d is not a palindrome\n", num);
    }
    return 0;
}