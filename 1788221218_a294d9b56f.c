#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance[MAX_INSTANCE];
    if (instance[0].instance_count == 0) {
        instance[0].value = value;
        instance[0].instance_count = 1;
    }
    return &instance[0];
}

// Command Pattern
typedef struct Command {
    void (*execute)();
} Command;

void command_execute(Command* command) {
    if (command) {
        command->execute();
    }
}

// Strategy Pattern
typedef struct Strategy {
    int (*calculate)(int, int);
} Strategy;

int addition(int a, int b) {
    return a + b;
}

int subtraction(int a, int b) {
    return a - b;
}

int strategy_calculate(Strategy* strategy, int a, int b) {
    if (strategy) {
        return strategy->calculate(a, b);
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    int a = rand() % 50;
    int b = rand() % 50;
    Strategy strategies[] = {{addition}, {subtraction}};
    int operation = rand() % 2;
    int result = strategy_calculate(&strategies[operation], a, b);
    printf("Operation: %s\n", operation == 0 ? "Addition" : "Subtraction");
    printf("Result: %d\n", result);

    Command commands[] = {{.execute = (void (*)())printf}, {.execute = (void (*)())puts}};
    int command_index = rand() % 2;
    command_execute(&commands[command_index], "Random command executed");

    return 0;
}