#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory design pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingleton(void) {
    getInstance();
}

Factory factory = {createSingleton};

// Strategy design pattern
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

// Command design pattern
typedef struct {
    void (*execute)(void);
} Command;

void executeStrategyA(void) {
    int data = getInstance()->data;
    strategies[0](data);
}

void executeStrategyB(void) {
    int data = getInstance()->data;
    strategies[1](data);
}

Command commands[2] = {executeStrategyA, executeStrategyB};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    commands[choice]();
    return 0;
}