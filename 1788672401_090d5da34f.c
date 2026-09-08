#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand();
    return &instance;
}

// Strategy pattern implementation
typedef struct {
    void (*operation)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value * value);
}

Strategy* getStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->operation = strategy1;
    } else {
        strategy->operation = strategy2;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    int choice = rand() % 2 + 1;
    Strategy* strategy = getStrategy(choice);

    strategy->operation(instance->value);

    free(strategy);

    return 0;
}