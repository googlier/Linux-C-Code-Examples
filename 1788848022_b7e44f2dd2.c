#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* singleton = getInstance();
    printf("Strategy A: Data = %d\n", singleton->data);
}

void strategyB() {
    Singleton* singleton = getInstance();
    printf("Strategy B: Data = %d\n", singleton->data);
}

int main() {
    srand(time(NULL));

    Strategy* strategies[] = { (Strategy*)&strategyA, (Strategy*)&strategyB };
    int count = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < count; i++) {
        strategies[i]->execute();
    }

    for (int i = 0; i < count; i++) {
        strategies[i]->execute();
    }

    return 0;
}