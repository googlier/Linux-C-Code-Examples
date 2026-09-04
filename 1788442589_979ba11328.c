#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstCall = 1;
    if(firstCall) {
        instance.value = rand() % 100;
        firstCall = 0;
    }
    return &instance;
}

// Command Design Pattern
typedef struct {
    int (*execute)(int);
} Command;

int add(int a) {
    return getInstance()->value + a;
}

int subtract(int a) {
    return getInstance()->value - a;
}

void setCommand(Command* cmd, int (*func)(int)) {
    cmd->execute = func;
}

int main() {
    srand(time(0));
    Command command;
    setCommand(&command, add);
    printf("Random value: %d\n", getInstance()->value);
    printf("Add 5: %d\n", command.execute(5));
    setCommand(&command, subtract);
    printf("Subtract 3: %d\n", command.execute(3));
    return 0;
}