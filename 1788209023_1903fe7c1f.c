#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_NUM;
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void StrategyA(int num) {
    printf("Strategy A: %d\n", num * num);
}

void StrategyB(int num) {
    printf("Strategy B: %d\n", num * 2);
}

void executeStrategy(Strategy strategy, int num) {
    strategy(num);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    int num = rand() % MAX_NUM;

    Strategy strategy = NULL;
    if (num % 2 == 0) {
        strategy = StrategyA;
    } else {
        strategy = StrategyB;
    }

    executeStrategy(strategy, num);

    return 0;
}