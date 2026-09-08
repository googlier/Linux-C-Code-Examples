#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Command Design Pattern
typedef void (*Command)();
void executeCommand(Command cmd) {
    cmd();
}

// Strategy Design Pattern
typedef int (*Strategy)(int, int);
int add(int a, int b) {
    return a + b;
}
int subtract(int a, int b) {
    return a - b;
}
int multiply(int a, int b) {
    return a * b;
}
int divide(int a, int b) {
    if (b != 0) return a / b;
    return 0;
}
Strategy getStrategy(char operator) {
    switch (operator) {
        case '+': return add;
        case '-': return subtract;
        case '*': return multiply;
        case '/': return divide;
        default: return NULL;
    }
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    char operator = (char)(rand() % 4 + '+');

    Singleton* singleton = getInstance();
    singleton->data = a + b;

    Strategy strategy = getStrategy(operator);
    if (strategy != NULL) {
        int result = strategy(a, b);
        printf("Result: %d\n", result);
    } else {
        printf("Invalid operator\n");
    }

    executeCommand((Command)printf);

    return 0;
}