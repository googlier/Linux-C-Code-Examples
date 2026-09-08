#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instanceData;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;

    if (firstTime) {
        instance.instanceData = rand() % 100;
        firstTime = 0;
    }

    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void strategyC() {
    printf("Executing Strategy C\n");
}

void executeStrategy(Strategy* strategy) {
    if (strategy) {
        strategy->execute();
    }
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Instance Data: %d\n", singletonInstance->instanceData);

    // Strategy Usage
    Strategy strategies[3] = {{strategyA}, {strategyB}, {strategyC}};
    int randomStrategy = rand() % 3;
    executeStrategy(&strategies[randomStrategy]);

    return 0;
}