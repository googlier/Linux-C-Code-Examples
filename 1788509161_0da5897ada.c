#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int data;
    struct ListNode *next;
} ListNode;

typedef struct Stack {
    ListNode *top;
} Stack;

void push(Stack *stack, int data) {
    ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack *stack) {
    if (stack->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    int data = stack->top->data;
    ListNode *temp = stack->top;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

int isPalindrome(int n) {
    Stack stack;
    stack.top = NULL;
    int original = n, reversed = 0;
    while (n > 0) {
        push(&stack, n % 10);
        n /= 10;
    }
    while (stack.top != NULL) {
        reversed = reversed * 10 + pop(&stack);
    }
    return original == reversed;
}

int main() {
    srand(time(NULL));
    int num = rand() % 1000 + 1;
    printf("Number: %d\n", num);
    if (isPalindrome(num)) {
        printf("%d is a palindrome\n", num);
    } else {
        printf("%d is not a palindrome\n", num);
    }
    return 0;
}