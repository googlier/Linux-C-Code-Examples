#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main(void) {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Strategy Pattern
    int randomStrategy = rand() % strategyCount;
    strategies[randomStrategy]();

    return 0;
}