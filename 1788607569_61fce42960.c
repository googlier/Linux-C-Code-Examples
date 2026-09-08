#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1 executed with value: %d\n", value);
}

void strategy2(int value) {
    printf("Strategy 2 executed with value: %d\n", value);
}

void strategy3(int value) {
    printf("Strategy 3 executed with value: %d\n", value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singleton = getInstance(randomValue);
    Strategy *strategy;
    int randomStrategy = rand() % 3 + 1;

    switch(randomStrategy) {
        case 1:
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = strategy1;
            break;
        case 2:
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = strategy2;
            break;
        case 3:
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = strategy3;
            break;
    }

    strategy->execute(singleton->value);

    free(strategy);
    free(singleton->instance);

    return 0;
}