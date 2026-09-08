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
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeAdd(int x) {
    printf("Add 5: %d\n", x + 5);
}

void executeSubtract(int x) {
    printf("Subtract 3: %d\n", x - 3);
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeAdd;
        return strategy;
    } else if (strcmp(type, "subtract") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeSubtract;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = createStrategy("add");
    strategy->execute(singleton->value);

    free(strategy);

    return 0;
}