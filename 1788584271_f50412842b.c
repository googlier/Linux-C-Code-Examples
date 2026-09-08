#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instances;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL && instance->instances < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instances++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value + 10);
}

Strategy strategies[2] = {
    {strategy1},
    {strategy2}
};

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int value = singleton->value;
    int strategyIndex = rand() % 2;

    strategies[strategyIndex].execute(value);

    return 0;
}