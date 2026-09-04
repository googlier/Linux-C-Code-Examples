#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void action() {
    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
}

void commandExecute(Command *command) {
    command->execute();
}

int main() {
    srand(time(NULL));

    Command command = {action};
    commandExecute(&command);

    return 0;
}