#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num / 2);
}

void executeStrategy(Strategy* strategy, int num) {
    strategy->execute(num);
}

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Strategy
    Strategy strategies[2] = {{strategyA}, {strategyB}};
    executeStrategy(&strategies[rand() % 2], singleton->value);

    return 0;
}