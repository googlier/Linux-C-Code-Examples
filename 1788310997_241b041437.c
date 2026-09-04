#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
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
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void executeRandom() {
    printf("Executing random strategy with value: %d\n", getInstance()->value);
}

Strategy strategy = {executeRandom};

int main() {
    srand(time(NULL));
    Strategy* strategy = &strategy;
    strategy->execute();
    return 0;
}