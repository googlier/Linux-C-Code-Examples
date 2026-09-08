#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    instance.value = rand();
    return &instance;
}

// Command Design Pattern
typedef struct {
    void (*execute)(void);
} Command;

void commandExecute(Command *command) {
    if (command && command->execute) {
        command->execute();
    }
}

void commandExecuteSingleton(void) {
    Singleton *singleton = getSingleton();
    printf("Singleton value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));

    Command command;
    command.execute = commandExecuteSingleton;

    for (int i = 0; i < 5; i++) {
        commandExecute(&command);
    }

    return 0;
}