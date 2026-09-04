#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    Singleton* singleton = getInstance();
    printf("Strategy A: Value = %d\n", singleton->value);
}

void strategyB() {
    Singleton* singleton = getInstance();
    printf("Strategy B: Value = %d\n", singleton->value);
}

int main() {
    srand(time(NULL));

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    strategy->execute();

    return 0;
}