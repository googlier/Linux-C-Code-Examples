#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Executing Strategy 1: %d\n", value);
}

void strategy2(int value) {
    printf("Executing Strategy 2: %d\n", value);
}

void strategy3(int value) {
    printf("Executing Strategy 3: %d\n", value);
}

Strategy strategies[3] = {
    {strategy1},
    {strategy2},
    {strategy3}
};

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton *singleton = getInstance(value);
    int strategyIndex = rand() % 3;
    strategies[strategyIndex].execute(value);

    return 0;
}