#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Strategy Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

void executeStrategy(Strategy* strategy) {
    if (strategy != NULL) {
        strategy->execute();
    }
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy strategies[] = { { strategyA }, { strategyB } };
    int choice = rand() % 2;

    executeStrategy(&strategies[choice]);

    return 0;
}