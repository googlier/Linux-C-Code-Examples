#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void addOperation(int a) {
    printf("%d + 5 = %d\n", a, a + 5);
}

void multiplyOperation(int a) {
    printf("%d * 2 = %d\n", a, a * 2);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->operation(value);
}

int main() {
    srand(time(0));

    // Singleton usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Strategy usage
    Strategy strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy.operation = addOperation;
    } else {
        strategy.operation = multiplyOperation;
    }
    executeStrategy(&strategy, singletonInstance->value);

    return 0;
}