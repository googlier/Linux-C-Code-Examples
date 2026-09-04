#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern
typedef struct {
    void (*execute)();
} Command;

Command* createCommand(char* type) {
    if (strcmp(type, "Print") == 0) {
        Command* command = (Command*)malloc(sizeof(Command));
        command->execute = print;
        return command;
    } else if (strcmp(type, "Add") == 0) {
        Command* command = (Command*)malloc(sizeof(Command));
        command->execute = add;
        return command;
    }
    return NULL;
}

void print() {
    printf("Printing...\n");
}

void add() {
    int a, b, sum;
    a = rand() % 100;
    b = rand() % 100;
    sum = a + b;
    printf("Added: %d + %d = %d\n", a, b, sum);
}

int main() {
    srand(time(NULL));
    char* types[] = {"Print", "Add", "Print", "Add"};
    int count = sizeof(types) / sizeof(types[0]);
    Command* commands[count];

    for (int i = 0; i < count; i++) {
        commands[i] = createCommand(types[i]);
    }

    for (int i = 0; i < count; i++) {
        commands[i]->execute();
    }

    for (int i = 0; i < count; i++) {
        free(commands[i]);
    }

    return 0;
}