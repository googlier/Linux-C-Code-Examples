#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} Stack;

void initStack(Stack* stack) {
    stack->head = NULL;
}

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->head;
    stack->head = newNode;
}

int pop(Stack* stack) {
    if (stack->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->head;
    int data = temp->data;
    stack->head = stack->head->next;
    free(temp);
    return data;
}

int isPalindrome(int arr[], int size) {
    Stack stack;
    initStack(&stack);
    for (int i = 0; i < size; i++) {
        push(&stack, arr[i]);
    }
    for (int i = 0; i < size; i++) {
        if (pop(&stack) != arr[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    int arr[MAX];
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    if (isPalindrome(arr, size)) {
        printf("Array is a palindrome\n");
    } else {
        printf("Array is not a palindrome\n");
    }
    return 0;
}