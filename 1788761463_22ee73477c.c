#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(void);
} Factory;

Factory* createFactory() {
    Factory* factory = malloc(sizeof(Factory));
    factory->create = getInstance;
    return factory;
}

// Command Design Pattern
typedef struct {
    void (*execute)(void);
} Command;

void commandExecute(Command* command) {
    command->execute();
}

int main() {
    Factory* factory = createFactory();
    Singleton* singleton = factory->create();

    singleton->data = 42;

    Command* command = malloc(sizeof(Command));
    command->execute = (void (*)(void))commandExecute;

    commandExecute(command);

    printf("Singleton data: %d\n", singleton->data);

    free(factory);
    free(command);

    return 0;
}