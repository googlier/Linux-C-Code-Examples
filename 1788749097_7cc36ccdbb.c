#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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

// Strategy Design Pattern
typedef struct Strategy {
    void (*operation)(int);
} Strategy;

void addOperation(int a) {
    printf("Add: %d\n", a);
}

void subtractOperation(int a) {
    printf("Subtract: %d\n", a);
}

Strategy* createStrategy(char* operationType) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (strcmp(operationType, "add") == 0) {
        strategy->operation = addOperation;
    } else if (strcmp(operationType, "subtract") == 0) {
        strategy->operation = subtractOperation;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Strategy Pattern Usage
    Strategy* addStrategy = createStrategy("add");
    Strategy* subtractStrategy = createStrategy("subtract");

    addStrategy->operation(5);
    subtractStrategy->operation(10);

    free(addStrategy);
    free(subtractStrategy);

    free(singletonInstance);

    return 0;
}