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

// Command Design Pattern
typedef struct Command {
    void (*execute)();
} Command;

void commandExecute() {
    Singleton* singleton = getInstance();
    printf("Current Value: %d\n", singleton->value);
}

Command command = { .execute = commandExecute };

int main() {
    srand(time(NULL));
    command.execute();
    return 0;
}