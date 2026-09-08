#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

void strategyC(int value) {
    printf("Executing Strategy C: %d\n", value);
}

int main() {
    srand(time(NULL));
    
    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Instance Value: %d\n", singletonInstance->instance);
    
    // Strategy Pattern Usage
    Strategy strategies[3];
    strategies[0].execute = strategyA;
    strategies[1].execute = strategyB;
    strategies[2].execute = strategyC;
    
    int randomStrategy = rand() % 3;
    strategies[randomStrategy].execute(singletonInstance->instance);
    
    return 0;
}