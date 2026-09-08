#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void executeAdd() {
    printf("Adding numbers\n");
}

void executeSubtract() {
    printf("Subtracting numbers\n");
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeAdd;
        return strategy;
    } else if (strcmp(type, "subtract") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeSubtract;
        return strategy;
    }
    return NULL;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeCommand(Command* command) {
    command->execute();
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char type[10];
    printf("Enter strategy (add or subtract): ");
    scanf("%s", type);

    Strategy* strategy = createStrategy(type);
    if (strategy != NULL) {
        Command* command = (Command*)malloc(sizeof(Command));
        command->execute = strategy->execute;
        executeCommand(command);

        free(command);
    } else {
        printf("Invalid strategy type\n");
    }

    free(strategy);
    free(singleton);

    return 0;
}