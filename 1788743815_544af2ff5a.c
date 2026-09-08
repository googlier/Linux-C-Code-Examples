#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    Singleton* instance = getInstance();
    printf("Strategy A: %d\n", instance->data);
}

void strategyB(void) {
    Singleton* instance = getInstance();
    printf("Strategy B: %d\n", instance->data * 2);
}

int main() {
    srand(time(NULL));

    Strategy* strategies[] = {strategyA, strategyB};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int choice = rand() % numStrategies;
    strategies[choice]();

    return 0;
}