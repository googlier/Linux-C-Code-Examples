#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].value = rand() % 100;
        instanceCount++;
    }
    return &instance[0];
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    Singleton* singleton = getInstance();
    printf("Strategy A: Value = %d\n", singleton->value);
}

void strategyB(void) {
    Singleton* singleton = getInstance();
    printf("Strategy B: Value = %d\n", singleton->value);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

int main(void) {
    srand(time(NULL));
    int choice = rand() % 2;

    strategies[choice].execute();

    return 0;
}