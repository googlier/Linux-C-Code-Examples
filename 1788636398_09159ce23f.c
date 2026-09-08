#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Command Design Pattern
typedef void (*Command)();

typedef struct CommandPattern {
    Command command;
    struct CommandPattern* next;
} CommandPattern;

void execute(Command command) {
    command();
}

void addCommand(CommandPattern* head, Command command) {
    CommandPattern* newCommand = (CommandPattern*)malloc(sizeof(CommandPattern));
    newCommand->command = command;
    newCommand->next = NULL;
    if (head->next == NULL) {
        head->next = newCommand;
    } else {
        CommandPattern* temp = head->next;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newCommand;
    }
}

void executeAll(CommandPattern* head) {
    CommandPattern* temp = head->next;
    while (temp != NULL) {
        execute(temp->command);
        temp = temp->next;
    }
}

// Problem: Implement a program that uses the Singleton and Command Design Patterns to create a system where you can set a value and then execute a series of commands that either increments or decrements the value

int main() {
    srand(time(0));

    Singleton* singleton = getInstance(0);
    CommandPattern commands = {NULL, NULL};

    Command increment = [singleton]() { singleton->value++; };
    Command decrement = [singleton]() { singleton->value--; };

    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            addCommand(&commands, increment);
        } else {
            addCommand(&commands, decrement);
        }
    }

    executeAll(&commands);

    printf("Final value: %d\n", singleton->value);

    return 0;
}