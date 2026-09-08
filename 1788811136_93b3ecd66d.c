#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Executing strategy B: %d\n", value * 3);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory design pattern
typedef struct {
    Strategy (*createStrategy)(int);
} Factory;

Factory factory = {strategies[rand() % 2].execute};

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int value = singleton->value;
    factory.createStrategy(value);
    return 0;
}