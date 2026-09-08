#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Command Design Pattern
typedef void (*Command)();

typedef struct {
    Command cmd;
} CommandWrapper;

void execute(CommandWrapper *wrapper) {
    wrapper->cmd();
}

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(0));

    CommandWrapper wrapper;
    wrapper.cmd = printValue;

    for (int i = 0; i < 5; i++) {
        execute(&wrapper);
    }

    return 0;
}