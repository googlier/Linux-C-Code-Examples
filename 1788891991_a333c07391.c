#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*execute)(int);
} Command;

void executeAdd(int value) {
    Singleton* instance = getInstance();
    instance->value += value;
    printf("Value after add: %d\n", instance->value);
}

void executeSubtract(int value) {
    Singleton* instance = getInstance();
    instance->value -= value;
    printf("Value after subtract: %d\n", instance->value);
}

Command* createCommand(int type, int value) {
    Command* command = (Command*)malloc(sizeof(Command));
    if (type == 1) {
        command->execute = executeAdd;
    } else {
        command->execute = executeSubtract;
    }
    command->execute(value);
    return command;
}

int main() {
    srand(time(0));
    int commandType = rand() % 2 + 1;
    int commandValue = rand() % 50;
    createCommand(commandType, commandValue);
    return 0;
}