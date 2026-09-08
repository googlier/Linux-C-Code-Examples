#include <stdio.h>
#include <stdlib.h>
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
    int (*create)();
} Factory;

Factory* getFactory() {
    static Factory factory = { getInstance };
    return &factory;
}

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void executeCommand(Command* command) {
    command->execute();
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    Singleton* singleton = factory->create();

    Command command = { (void (*)())executeCommand };
    command.execute = (void (*)())singleton;

    executeCommand(&command);

    return 0;
}