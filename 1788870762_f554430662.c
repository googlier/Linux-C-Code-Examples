#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void Strategy1(int value) {
    printf("Strategy 1: %d\n", value);
}

void Strategy2(int value) {
    printf("Strategy 2: %d\n", value * 2);
}

void Strategy3(int value) {
    printf("Strategy 3: %d\n", value + 10);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategies[] = {Strategy1, Strategy2, Strategy3};
    int strategyIndex = rand() % 3;
    strategies[strategyIndex](singleton->value);

    return 0;
}