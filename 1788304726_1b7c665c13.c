#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Command Pattern
typedef struct {
    void (*execute)(void);
} Command;

void action() {
    printf("Action performed\n");
}

Command command = {action};

// Strategy Pattern
typedef struct {
    void (*strategy)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x);
}

Strategy strategies[2] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    Singleton* instance = getInstance();
    instance->value = choice;

    if (choice == 0) {
        command.execute();
    } else if (choice == 1) {
        strategies[0].strategy(instance->value);
    } else {
        strategies[1].strategy(instance->value);
    }

    return 0;
}