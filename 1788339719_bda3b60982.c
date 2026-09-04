#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createInstanceA() {
    Singleton* instance = getInstance();
    printf("Instance A: Data = %d\n", instance->data);
}

void createInstanceB() {
    Singleton* instance = getInstance();
    printf("Instance B: Data = %d\n", instance->data);
}

Factory factoryA = { createInstanceA };
Factory factoryB = { createInstanceB };

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void executeCommandA() {
    factoryA.createInstance();
}

void executeCommandB() {
    factoryB.createInstance();
}

Command commandA = { executeCommandA };
Command commandB = { executeCommandB };

int main() {
    srand(time(0));

    Command* commands[] = { &commandA, &commandB };
    int randomIndex = rand() % 2;

    commands[randomIndex]->execute();

    return 0;
}