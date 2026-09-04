#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Command Design Pattern
typedef void (*Command)();

typedef struct CommandContext {
    Command command;
} CommandContext;

void executeCommand(CommandContext *context) {
    if (context->command != NULL) {
        context->command();
    }
}

void printValue() {
    Singleton *singleton = getInstance();
    printf("Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));

    CommandContext context;
    context.command = printValue;

    executeCommand(&context);

    return 0;
}