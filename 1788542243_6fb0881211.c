#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstCall = 1;
    if(firstCall) {
        instance.data = rand() % 100;
        firstCall = 0;
    }
    return &instance;
}

// Strategy Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

Operation getOperation(char op) {
    switch(op) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            printf("Invalid operation\n");
            exit(1);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char op;
    int a, b;
    printf("Enter operation (+ or -): ");
    scanf(" %c", &op);
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    Operation operation = getOperation(op);
    operation(a, b);

    return 0;
}