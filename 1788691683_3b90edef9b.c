#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void add(int a) {
    printf("Adding: %d\n", a);
}

void subtract(int a) {
    printf("Subtracting: %d\n", a);
}

Strategy strategies[] = { {add}, {subtract} };

// Command Design Pattern
typedef struct {
    Strategy strategy;
    int value;
} Command;

void executeCommand(Command* command) {
    command->strategy.execute(command->value);
}

int main() {
    srand(time(NULL));
    
    Command command;
    command.value = rand() % 2;
    command.strategy = strategies[command.value];
    
    executeCommand(&command);
    
    return 0;
}