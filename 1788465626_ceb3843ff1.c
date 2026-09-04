#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char data[MAX_LENGTH];
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void push(Stack* stack, char item) {
    stack->data[stack->size++] = item;
}

char pop(Stack* stack) {
    if (isEmpty(stack)) {
        return '\0';
    }
    return stack->data[--stack->size];
}

int isPalindrome(char* str) {
    int len = strlen(str);
    Stack* stack = createStack();
    for (int i = 0; i < len / 2; i++) {
        push(stack, str[i]);
    }
    if (len % 2 != 0) {
        i++;
    }
    while (i < len) {
        char popped = pop(stack);
        if (popped != str[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char str[MAX_LENGTH];
    printf("Enter a string: ");
    scanf("%s", str);
    if (isPalindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    return 0;
}