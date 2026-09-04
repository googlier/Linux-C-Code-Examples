#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int count;
} Counter;

Counter* getCounter() {
    static Counter* counter = NULL;
    if (counter == NULL) {
        counter = (Counter*)malloc(sizeof(Counter));
        counter->count = 0;
    }
    return counter;
}

// Factory Design Pattern
typedef struct {
    void (*execute)(int);
} Command;

Command* createCommand(int type) {
    if (type == 1) {
        Command* command = (Command*)malloc(sizeof(Command));
        command->execute = (void (*)(int))printf;
        return command;
    } else if (type == 2) {
        Command* command = (Command*)malloc(sizeof(Command));
        command->execute = (void (*)(int))getCounter;
        return command;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int commandType = rand() % 2 + 1;
    Command* command = createCommand(commandType);
    if (commandType == 1) {
        command->execute(10);
    } else if (commandType == 2) {
        Counter* counter = command->execute(0);
        printf("Counter value: %d\n", counter->count);
    }
    free(command);
    return 0;
}