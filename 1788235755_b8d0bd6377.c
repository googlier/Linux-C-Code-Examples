#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Command Pattern
typedef struct {
    void (*execute)(int);
} Command;

void set_value(Singleton* instance, int value) {
    instance->value = value;
}

void command_execute(Command* command, int value) {
    command->execute(value);
}

int main() {
    srand(time(NULL));

    Command command;
    command.execute = set_value;

    Singleton* instance = getInstance();
    printf("Initial Value: %d\n", instance->value);

    command_execute(&command, rand() % 100);
    printf("New Value: %d\n", instance->value);

    return 0;
}