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
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int strategyA(int a) {
    return a * 2;
}

int strategyB(int a) {
    return a + 5;
}

Strategy strategies[] = {strategyA, strategyB};
int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int choice = rand() % numStrategies;
    int input = rand() % 10;
    int result = strategies[choice](input);
    printf("Strategy %d result: %d\n", choice, result);

    return 0;
}