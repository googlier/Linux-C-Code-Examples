#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num * 3);
}

void executeStrategy(Strategy* strategy, int num) {
    strategy->execute(num);
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[2] = { {strategyA}, {strategyB} };
    int randomStrategy = rand() % 2;

    executeStrategy(&strategies[randomStrategy], singleton->value);

    return 0;
}