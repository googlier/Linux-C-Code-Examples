#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

Stack* createStack() {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->top = NULL;
    return s;
}

int isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *temp = s->top;
    int popped = temp->data;
    s->top = s->top->next;
    free(temp);
    return popped;
}

void shuffle(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[MAX];
    int n = 20;

    // Generate random array
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original Array: ");
    printArray(arr, n);

    // Shuffle the array
    shuffle(arr, n);

    printf("Shuffled Array: ");
    printArray(arr, n);

    // Use stack to reverse the array
    Stack *s = createStack();
    for (int i = 0; i < n; i++) {
        push(s, arr[i]);
    }

    printf("Reversed Array: ");
    for (int i = 0; i < n; i++) {
        arr[i] = pop(s);
    }
    printArray(arr, n);

    return 0;
}