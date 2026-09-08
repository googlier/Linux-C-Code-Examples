#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int value) {
    printf("Operation A: %d\n", value);
}

void operationB(int value) {
    printf("Operation B: %d\n", value);
}

Strategy strategies[] = {operationA, operationB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    int randomStrategy = rand() % strategyCount;
    strategies[randomStrategy](singletonInstance->value);
    return 0;
}