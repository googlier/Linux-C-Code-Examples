#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = malloc(sizeof(Singleton));
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton *singleton = getInstance();
    printf("Executing Strategy A: Value = %d\n", singleton->value);
}

void strategyB() {
    Singleton *singleton = getInstance();
    printf("Executing Strategy B: Value = %d\n", singleton->value);
}

void executeStrategy(Strategy *strategy) {
    strategy->execute();
}

int main() {
    srand(time(0));

    Strategy strategies[] = { {strategyA}, {strategyB} };
    int choice = rand() % 2;

    executeStrategy(&strategies[choice]);

    return 0;
}