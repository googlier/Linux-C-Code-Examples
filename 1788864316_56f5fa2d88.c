#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

Strategy* getStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->operation = operationA;
    } else {
        strategy->operation = operationB;
    }
    return strategy;
}

// Command Pattern
typedef struct {
    void (*execute)();
} Command;

void commandExecute(Command* command) {
    if (command != NULL) {
        command->execute();
    }
}

void executeOperation(Strategy* strategy) {
    printf("Executing operation\n");
    strategy->operation();
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int choice = rand() % 2 + 1;
    Strategy* strategy = getStrategy(choice);
    Command command = {executeOperation};
    command.execute = (void (*)(void*))commandExecute;

    commandExecute(&command, strategy);

    free(singleton);
    free(strategy);
    free(&command);

    return 0;
}