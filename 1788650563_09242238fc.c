#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int initialized = 0;

    if (!initialized) {
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance[i].value = rand() % 100;
            instance[i].count = 0;
        }
        initialized = 1;
    }

    return &instance[rand() % MAX_INSTANCES];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int randomValue = singleton->value;

    int strategyIndex = rand() % 2;
    executeStrategy(&strategies[strategyIndex], randomValue);

    return 0;
}