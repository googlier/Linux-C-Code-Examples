#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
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

void executeStrategy(Strategy* strategy, int a, int b) {
    printf("Result: %d\n", strategy->operation(a, b));
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy
    Strategy strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy.operation = add;
    } else {
        strategy.operation = subtract;
    }
    executeStrategy(&strategy, 10, 5);

    return 0;
}