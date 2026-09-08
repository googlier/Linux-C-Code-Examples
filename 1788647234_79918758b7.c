#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void printValue(int value) {
    printf("Value: %d\n", value);
}

Strategy strategies[] = {
    {printValue}
};

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int randomValue = rand() % 100;
    executeStrategy(&strategies[0], randomValue);

    return 0;
}