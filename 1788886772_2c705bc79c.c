#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void operationA(int num) {
    printf("Operation A: %d\n", num);
}

void operationB(int num) {
    printf("Operation B: %d\n", num);
}

Strategy strategies[] = {operationA, operationB};
int strategyIndex = 0;

void setStrategy(int index) {
    if (index >= 0 && index < 2) {
        strategyIndex = index;
    }
}

void executeStrategy(int num) {
    strategies[strategyIndex](num);
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
    freeInstance();

    setStrategy(rand() % 2);
    executeStrategy(singleton->value);

    return 0;
}