#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(int choice) {
    static Strategy strategies[] = { {strategyA}, {strategyB} };
    return &strategies[choice % 2];
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singletonInstance = getInstance(42);
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Strategy Usage
    Strategy* strategy = getStrategy(rand());
    strategy->execute();

    return 0;
}