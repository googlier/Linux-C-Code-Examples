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
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

Strategy* getStrategy(char* type) {
    if (strcmp(type, "A") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
        return strategy;
    } else if (strcmp(type, "B") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
        return strategy;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char strategyType[2];
    printf("Choose Strategy (A/B): ");
    scanf("%s", strategyType);

    Strategy* strategy = getStrategy(strategyType);
    if (strategy != NULL) {
        strategy->execute(singleton->value);
        free(strategy);
    } else {
        printf("Invalid Strategy\n");
    }

    return 0;
}