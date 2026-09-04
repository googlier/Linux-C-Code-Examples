#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int value) {
    return value + 1;
}

int addTwo(int value) {
    return value + 2;
}

Strategy strategies[] = {
    { addOne },
    { addTwo }
};

// Command Design Pattern
typedef struct Command {
    int (*execute)(int);
} Command;

void executeCommand(Command *command, int value) {
    printf("Result: %d\n", command->execute(value));
}

int main() {
    srand(time(0));

    int value = rand() % 100;
    Strategy *strategy = &strategies[rand() % 2];
    Command command = { strategy->execute };

    Singleton *singleton = getInstance(value);
    printf("Singleton Data: %d\n", singleton->data);

    executeCommand(&command, value);

    return 0;
}