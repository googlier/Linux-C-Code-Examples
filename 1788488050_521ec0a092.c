#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)(int);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(int);
} Command;

void executeCommand(Command* command, int data) {
    command->execute(data);
}

void commandExecute(int data) {
    Singleton* instance = getInstance(data);
    printf("Data in Singleton: %d\n", instance->data);
}

Command* createCommand() {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = commandExecute;
    return command;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Factory* factory = createFactory();
    Command* command = createCommand();

    executeCommand(command, randomData);

    free(factory);
    free(command);

    return 0;
}