#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Random value initialization
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* strategy, int (*func)(int, int)) {
    strategy->operation = func;
}

int executeStrategy(Strategy* strategy, int a, int b) {
    return strategy->operation(a, b);
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    int* singletonValue = getInstance();
    printf("Singleton Value: %d\n", *singletonValue);

    // Strategy pattern usage
    Strategy strategy;
    setStrategy(&strategy, add);
    int resultAdd = executeStrategy(&strategy, 10, 5);
    printf("Addition Result: %d\n", resultAdd);

    setStrategy(&strategy, subtract);
    int resultSubtract = executeStrategy(&strategy, 10, 5);
    printf("Subtraction Result: %d\n", resultSubtract);

    return 0;
}