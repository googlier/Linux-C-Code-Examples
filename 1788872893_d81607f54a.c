#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX_VALUE;
        instance->instance = instance;
    }
    return instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->value;
}

// Command Design Pattern
typedef struct Command {
    int (*execute)();
} Command;

void executeCommand(Command* command) {
    command->execute();
}

int incrementValue() {
    int value = getValue();
    value++;
    getInstance()->value = value;
    return value;
}

Command incrementCommand = {incrementValue};

int main() {
    srand(time(0));
    executeCommand(&incrementCommand);
    printf("Value: %d\n", getValue());
    return 0;
}