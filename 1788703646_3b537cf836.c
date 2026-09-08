#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Command Design Pattern
typedef struct {
    Strategy* strategy;
    int value;
    void (*execute)(void*);
} Command;

void commandExecute(void* command) {
    Command* cmd = (Command*)command;
    cmd->strategy->execute(cmd->value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Command command;
    command.strategy = &strategies[rand() % 2];
    command.value = singleton->value;
    commandExecute(&command);

    free(singleton);
    return 0;
}