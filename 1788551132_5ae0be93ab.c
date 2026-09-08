#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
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

// Factory Pattern Implementation
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

// Command Pattern Implementation
typedef struct {
    void (*execute)();
} Command;

void executeCommand() {
    Singleton* instance = factory.createInstance();
    printf("Random Value: %d\n", instance->value);
}

Command command = {
    .execute = executeCommand
};

int main() {
    srand(time(NULL));
    command.execute();
    return 0;
}