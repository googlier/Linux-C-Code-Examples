```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instanceCount++;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = 0;

void setStrategy(int index) {
    if (index >= 0 && index < sizeof(strategies) / sizeof(strategies[0])) {
        strategyIndex = index;
    }
}

void executeStrategy(int value) {
    strategies[strategyIndex](value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int value = singleton->value;
    executeStrategy(value);

    setStrategy(1);
    executeStrategy(value);

    return 0;
}
```