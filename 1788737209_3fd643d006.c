#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    int (*createInstance)(void);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

// Command Pattern Implementation
typedef struct {
    void (*execute)(void);
} Command;

void executeSingleton(void) {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

Command* createCommand() {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = executeSingleton;
    return command;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    instance->value = rand() % 100;

    Factory* factory = createFactory();
    Command* command = factory->createInstance();

    command->execute();

    free(command);
    free(factory);

    return 0;
}