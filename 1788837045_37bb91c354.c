#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int num) {
    return num * num;
}

int strategyB(int num) {
    return num + 10;
}

int strategyC(int num) {
    return num - 5;
}

void performStrategy(Strategy *strategy, int num) {
    printf("Result: %d\n", strategy->execute(num));
}

int main() {
    srand(time(NULL));

    Singleton *singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy strategies[] = { {strategyA}, {strategyB}, {strategyC} };
    int randomIndex = rand() % 3;

    performStrategy(&strategies[randomIndex], singletonInstance->value);

    return 0;
}