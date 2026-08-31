```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int value) {
    printf("Operation A: %d\n", value);
}

void operationB(int value) {
    printf("Operation B: %d\n", value);
}

void executeStrategy(Strategy *strategy, int value) {
    strategy->operation(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance();
    singletonInstance->data = randomValue;

    Strategy* strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = operationA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = operationB;
    }

    executeStrategy(strategy, singletonInstance->data);

    free(strategy);

    return 0;
}
```