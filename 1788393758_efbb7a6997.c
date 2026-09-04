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

// Command Pattern
typedef struct Command {
    void (*execute)(struct Command*);
} Command;

void lightOn(Command* command) {
    printf("Light is ON\n");
}

void lightOff(Command* command) {
    printf("Light is OFF\n");
}

Command* createLightOnCommand() {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = lightOn;
    return command;
}

Command* createLightOffCommand() {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = lightOff;
    return command;
}

// Client Code
int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    Command* command = (rand() % 2 == 0) ? createLightOnCommand() : createLightOffCommand();
    command->execute(command);

    free(singleton);
    free(command);

    return 0;
}