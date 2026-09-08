#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executePrintValue(void) {
    Singleton* singleton = getInstance();
    printf("Value: %d\n", singleton->value);
}

Command* createCommand(void) {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = executePrintValue;
    return command;
}

int main() {
    srand(time(NULL));
    Command* command = createCommand();
    command->execute();
    free(command);
    return 0;
}