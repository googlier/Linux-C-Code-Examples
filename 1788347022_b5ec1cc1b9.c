#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = data;
            instance_count++;
        } else {
            instance->data = data;
        }
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

Strategy strategies[2] = {strategyA, strategyB};

// Factory Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createStrategyA(int data) {
    return (Strategy*)strategyA;
}

Strategy* createStrategyB(int data) {
    return (Strategy*)strategyB;
}

StrategyFactory strategyFactory = {createStrategyA, createStrategyB};

int main() {
    srand(time(0));

    int choice = rand() % 2;
    int data = rand() % 100;

    Strategy* strategy = strategyFactory.createStrategy(choice);
    Singleton* singleton = getSingletonInstance(data);

    printf("Singleton data: %d\n", singleton->data);
    strategy->execute(data);

    return 0;
}