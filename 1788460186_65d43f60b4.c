#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)() ;
} Factory;

void createSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

Factory factory = {createSingleton};

// Strategy Design Pattern
typedef struct {
    void (*execute)() ;
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[2] = {strategyA, strategyB};

// Command Design Pattern
typedef struct {
    void (*execute)() ;
} Command;

void commandExecute(Command* cmd) {
    cmd->execute();
}

Command commands[2] = {strategies[0], strategies[1]};

int main() {
    srand(time(NULL));

    Factory* myFactory = &factory;
    myFactory->create();

    Command* myCommand = &commands[rand() % 2];
    commandExecute(myCommand);

    return 0;
}