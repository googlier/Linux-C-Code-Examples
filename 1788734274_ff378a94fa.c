#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*createInstance)(void);
} Factory;

void createSingletonInstance() {
    Singleton* instance = getInstance();
    instance->data = rand() % 100;
}

Factory* getFactory() {
    static Factory factory = {createSingletonInstance};
    return &factory;
}

// Strategy Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[] = {strategy1, strategy2};

// Command Pattern
typedef struct {
    void (*execute)(void);
} Command;

void commandExecute(Command* command) {
    if (command) {
        command->execute();
    }
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory();
    factory->createInstance();

    Strategy* strategy = &strategies[rand() % 2];
    Command command = {strategy->execute};

    commandExecute(&command);

    return 0;
}