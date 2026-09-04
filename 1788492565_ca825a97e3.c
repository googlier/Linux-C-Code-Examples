#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX 100
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % MAX;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[2] = {{add}, {subtract}};

// Command Pattern
typedef struct Command {
    void (*execute)(int, int);
    int a;
    int b;
} Command;

void executeCommand(Command* command) {
    command->execute(command->a, command->b);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int a = rand() % MAX;
    int b = rand() % MAX;
    int choice = rand() % 2;

    Strategy strategy = strategies[choice];
    printf("Strategy: %d\n", choice);
    printf("Result: %d\n", strategy.execute(a, b));

    Command command = {strategy.execute, a, b};
    printf("Command Result: ");
    executeCommand(&command);

    return 0;
}