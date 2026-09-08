#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instanceCount++;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int x) {
    printf("Operation A: %d\n", x);
}

void operationB(int x) {
    printf("Operation B: %d\n", x * x);
}

void operationC(int x) {
    printf("Operation C: %d\n", x + 10);
}

Strategy strategies[] = { {operationA}, {operationB}, {operationC} };

// Factory Method Pattern
typedef struct {
    Strategy strategy;
} Factory;

Factory createFactory(int index) {
    Factory factory;
    factory.strategy = strategies[index % 3];
    return factory;
}

// Command Pattern
typedef struct {
    void (*execute)(int);
} Command;

void executeCommand(Command* cmd, int x) {
    cmd->execute(x);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Factory factory = createFactory(rand() % 3);
    Command command = { factory.strategy.operation };

    executeCommand(&command, singleton->value);

    return 0;
}