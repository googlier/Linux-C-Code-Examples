#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Command Design Pattern
typedef void (*Command)();

struct CommandStruct {
    Command command;
};

void executeCommand(struct CommandStruct *commandStruct) {
    commandStruct->command();
}

void printValue() {
    struct Singleton *singleton = getInstance();
    printf("Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));

    struct CommandStruct commandStruct;
    commandStruct.command = printValue;

    executeCommand(&commandStruct);

    freeInstance();

    return 0;
}