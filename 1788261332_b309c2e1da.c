#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (instance == NULL) {
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Design Pattern
typedef int (*Operation)(int, int);

Operation getOperation(char op) {
    switch (op) {
        case '+':
            return (Operation)add;
        case '-':
            return (Operation)subtract;
        case '*':
            return (Operation)multiply;
        case '/':
            return (Operation)divide;
        default:
            return NULL;
    }
}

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
    if (b == 0) {
        return -1;
    }
    return a / b;
}

// Strategy Design Pattern
typedef struct {
    Operation operation;
    char symbol;
} Strategy;

Strategy strategies[] = {
    {add, '+'},
    {subtract, '-'},
    {multiply, '*'},
    {divide, '/'}
};

void executeStrategy(int a, int b, char op) {
    Strategy* strategy = NULL;
    for (int i = 0; i < sizeof(strategies) / sizeof(strategies[0]); i++) {
        if (strategies[i].symbol == op) {
            strategy = &strategies[i];
            break;
        }
    }
    if (strategy != NULL) {
        printf("%d %c %d = %d\n", a, strategy->symbol, b, strategy->operation(a, b));
    } else {
        printf("Invalid operation\n");
    }
}

int main() {
    srand(time(NULL));

    int* data = getInstance();
    int a = data[rand() % ARRAY_SIZE];
    int b = data[rand() % ARRAY_SIZE];
    char op = strategies[rand() % sizeof(strategies) / sizeof(strategies[0])].symbol;

    executeStrategy(a, b, op);

    free(data);
    return 0;
}