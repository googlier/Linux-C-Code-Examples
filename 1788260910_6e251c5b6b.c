#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(int);
} Creator;

void Creator_create(Creator* self, int value) {
    Singleton* instance = getInstance();
    instance->value = value;
}

Creator createCreator() {
    Creator creator = { .create = Creator_create };
    return creator;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void Strategy_execute(Strategy* self, int value) {
    Singleton* instance = getInstance();
    instance->value += value;
}

Strategy createStrategy() {
    Strategy strategy = { .execute = Strategy_execute };
    return strategy;
}

int main() {
    srand(time(NULL));

    Creator creator = createCreator();
    Strategy strategy = createStrategy();

    int randomValue = rand() % 100;
    creator.create(randomValue);

    printf("Initial value: %d\n", getInstance()->value);

    strategy.execute(10);
    printf("Value after addition: %d\n", getInstance()->value);

    strategy.execute(-5);
    printf("Value after subtraction: %d\n", getInstance()->value);

    return 0;
}