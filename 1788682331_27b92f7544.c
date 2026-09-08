#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->count = 0;
    }
    instance->count++;
    return instance;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = rand() % 2;

// Command Pattern Implementation
typedef struct {
    void (*execute)();
} Command;

void commandExecute(Command* command) {
    command->execute();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d, Count: %d\n", singleton->data, singleton->count);

    // Strategy Pattern Usage
    Strategy* selectedStrategy = &strategies[strategyIndex];
    printf("Selected Strategy Index: %d\n", strategyIndex);
    selectedStrategy->execute();

    // Command Pattern Usage
    Command command = {selectedStrategy->execute};
    commandExecute(&command);

    return 0;
}