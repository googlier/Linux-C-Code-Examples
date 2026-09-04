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
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

void strategyC(int value) {
    printf("Executing strategy C with value: %d\n", value);
}

Strategy strategies[] = { {strategyA}, {strategyB}, {strategyC} };

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    int choice = rand() % 3;
    strategies[choice].execute(singletonInstance->value);

    free(singletonInstance);
    return 0;
}