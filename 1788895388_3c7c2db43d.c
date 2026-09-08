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

void executeAdd(int value) {
    printf("Adding %d\n", value);
}

void executeSubtract(int value) {
    printf("Subtracting %d\n", value);
}

Strategy strategies[] = {
    {executeAdd},
    {executeSubtract}
};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton *singletonInstance = getInstance(randomValue);
    int choice = rand() % 2;
    strategies[choice].execute(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);
    return 0;
}