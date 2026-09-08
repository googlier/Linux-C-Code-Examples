#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;

int* getInstance() {
    if (instance_count >= MAX_INSTANCE) {
        return NULL;
    }
    static int instance = 42;
    instance_count++;
    return &instance;
}

// Factory Design Pattern
typedef int (*Operation)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Operation getOperation(char op) {
    switch (op) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {
    {strategyA},
    {strategyB}
};

int getStrategyIndex(char choice) {
    switch (choice) {
        case 'A':
            return 0;
        case 'B':
            return 1;
        default:
            return -1;
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    int* instance = getInstance();
    if (instance) {
        printf("Singleton Instance Value: %d\n", *instance);
    } else {
        printf("Singleton Instance Not Available\n");
    }

    // Factory Pattern Usage
    char op = rand() % 2 == 0 ? '+' : '-';
    Operation operation = getOperation(op);
    if (operation) {
        int a = rand() % 100;
        int b = rand() % 100;
        printf("Result of %c %d %d = %d\n", op, a, b, operation(a, b));
    } else {
        printf("Invalid Operation\n");
    }

    // Strategy Pattern Usage
    char choice = rand() % 2 == 0 ? 'A' : 'B';
    int index = getStrategyIndex(choice);
    if (index != -1) {
        strategies[index].execute();
    } else {
        printf("Invalid Strategy Choice\n");
    }

    return 0;
}