#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCE 1

static int instance_count = 0;
static int* instance = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
        instance_count++;
    }
    return instance;
}

// Command design pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void incrementInstance() {
    (*getInstance())++;
}

Command* createIncrementCommand() {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = incrementInstance;
    return cmd;
}

// Client code
int main() {
    srand(time(NULL));

    Command* cmd = createIncrementCommand();

    for (int i = 0; i < 10; i++) {
        cmd->execute();
        printf("Instance count: %d\n", *getInstance());
    }

    free(cmd);
    free(getInstance());

    return 0;
}