#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    Singleton* instance = getInstance();
    printf("Strategy A: Value = %d\n", instance->value);
}

void strategyB(void) {
    Singleton* instance = getInstance();
    printf("Strategy B: Value = %d\n", instance->value * 2);
}

void strategyC(void) {
    Singleton* instance = getInstance();
    printf("Strategy C: Value = %d\n", instance->value + 50);
}

int main(void) {
    srand(time(NULL));

    Strategy strategies[3];
    strategies[0].execute = strategyA;
    strategies[1].execute = strategyB;
    strategies[2].execute = strategyC;

    int choice = rand() % 3;
    strategies[choice].execute();

    return 0;
}