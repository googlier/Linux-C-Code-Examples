#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 42;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Factory getFactory(int type) {
    Factory factory;
    if (type == 1) {
        factory.createStrategy = strategy1;
    } else {
        factory.createStrategy = strategy2;
    }
    return factory;
}

// Command Pattern
typedef struct Command {
    void (*execute)();
} Command;

void executeCommand(Command* command) {
    if (command != NULL) {
        command->execute();
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    Factory factory = getFactory(rand() % 2 + 1);
    Strategy* strategy = factory.createStrategy();
    strategy->execute();

    // Command Pattern Usage
    Command command;
    command.execute = strategy->execute;
    executeCommand(&command);

    return 0;
}