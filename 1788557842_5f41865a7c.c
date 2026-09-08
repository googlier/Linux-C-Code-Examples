#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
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

// Strategy pattern implementation
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value + 50);
}

Strategy strategies[] = { { strategy1 }, { strategy2 } };

// Factory pattern implementation
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategy1(int value) {
    return &strategies[0];
}

Strategy* createStrategy2(int value) {
    return &strategies[1];
}

Factory factory = { .createStrategy = createStrategy1 };

// Command pattern implementation
typedef struct Command {
    void (*execute)(int);
} Command;

void executeCommand(Command* command, int value) {
    if (command != NULL) {
        command->execute(value);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int randomValue = rand() % SIZE;

    Factory* factory = &factory;
    Strategy* strategy = factory->createStrategy(randomValue);
    Command command = { .execute = strategy->execute };

    executeCommand(&command, singleton->data);

    free(singleton);
    return 0;
}