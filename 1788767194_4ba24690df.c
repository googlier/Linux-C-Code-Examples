#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

void performOperation(Strategy* strategy) {
    strategy->operation();
}

int main() {
    srand(time(0));
    
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    
    Strategy strategy;
    if (singleton->value % 2 == 0) {
        strategy.operation = operationA;
    } else {
        strategy.operation = operationB;
    }
    
    performOperation(&strategy);
    
    return 0;
}