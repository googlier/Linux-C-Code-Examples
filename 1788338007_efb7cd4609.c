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

void printNumber(int num) {
    printf("Number: %d\n", num);
}

void printSquare(int num) {
    printf("Square: %d\n", num * num);
}

Strategy strategies[2] = { {printNumber}, {printSquare} };

// Command Design Pattern
typedef struct {
    void (*execute)(int);
    int value;
} Command;

void executeCommand(Command* cmd) {
    cmd->execute(cmd->value);
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int strategyIndex = rand() % 2;
    Command command = {strategies[strategyIndex].execute, num};
    executeCommand(&command);

    return 0;
}