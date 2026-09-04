#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void commandExecute(Command* command) {
    if (command != NULL) {
        command->execute();
    }
}

void concreteCommandExecute() {
    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;

    Command command;
    command.execute = concreteCommandExecute;

    printf("Random number: %d\n", randomNumber);
    commandExecute(&command);

    return 0;
}