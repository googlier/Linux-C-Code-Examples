#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createInstance(int data) {
    printf("Instance created with data: %d\n", data);
}

Factory* getFactory() {
    static Factory factory = {createInstance};
    return &factory;
}

// Command Design Pattern
typedef struct {
    void (*execute)(int);
} Command;

void executeCommand(int data) {
    printf("Command executed with data: %d\n", data);
}

Command* getCommand() {
    static Command command = {executeCommand};
    return &command;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Pattern
    Factory* factory = getFactory();
    factory->create(rand() % 100);

    // Command Pattern
    Command* command = getCommand();
    command->execute(rand() % 100);

    return 0;
}