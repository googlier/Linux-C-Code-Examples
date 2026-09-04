#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* SingletonInstance = NULL;

Singleton* GetSingletonInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = (Singleton*)malloc(sizeof(Singleton));
        SingletonInstance->data = rand() % 100;
        SingletonInstance->get_data = &GetSingletonInstance->data;
    }
    return SingletonInstance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void StrategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

Strategy strategies[] = {StrategyA, StrategyB};

// Command Pattern
typedef struct {
    void (*execute)(void);
} Command;

void CommandExecute(Command* cmd) {
    if (cmd != NULL && cmd->execute != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* instance = GetSingletonInstance();
    printf("Singleton Data: %d\n", instance->get_data());

    // Strategy Usage
    int strategyIndex = rand() % 2;
    Command command = {.execute = strategies[strategyIndex]};
    CommandExecute(&command);

    return 0;
}