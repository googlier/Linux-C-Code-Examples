#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
    int value;
} Singleton;

Singleton* getInstance(int id) {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count].id = id;
        instance[count].value = rand() % 100;
        count++;
    }

    return &instance[id];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d / 2 = %d\n", value, value / 2);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(0);
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategyA, strategyB};
    executeStrategy(&strategies[rand() % 2], singleton->value);

    return 0;
}