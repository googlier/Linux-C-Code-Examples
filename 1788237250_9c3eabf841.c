#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAddition(int value) {
    printf("Adding %d\n", value);
}

void executeSubtraction(int value) {
    printf("Subtracting %d\n", value);
}

Strategy strategies[] = {
    {executeAddition},
    {executeSubtraction}
};

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton *singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    int strategyIndex = rand() % 2;
    strategies[strategyIndex].execute(value);

    return 0;
}