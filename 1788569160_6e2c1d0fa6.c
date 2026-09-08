#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand();
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int, int);
void add(int a, int b) { printf("%d + %d = %d\n", a, b, a + b); }
void subtract(int a, int b) { printf("%d - %d = %d\n", a, b, a - b); }
void multiply(int a, int b) { printf("%d * %d = %d\n", a, b, a * b); }

Strategy getStrategy(char op) {
    switch(op) {
        case '+': return add;
        case '-': return subtract;
        case '*': return multiply;
        default: return NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Strategy strategy = getStrategy('+');
    if (strategy) strategy(5, 3);

    strategy = getStrategy('*');
    if (strategy) strategy(4, 2);

    return 0;
}