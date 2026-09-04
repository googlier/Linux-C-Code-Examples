#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        return instance;
    } else {
        return NULL;
    }
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

typedef struct RandomCommand {
    Command cmd;
    void (*randomAction)(void);
} RandomCommand;

void randomAction(void) {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        printf("Random Value: %d\n", instance->value);
        free(instance);
    } else {
        printf("Singleton instance limit reached.\n");
    }
}

void randomCommandExecute(void) {
    Command cmd;
    cmd.execute = randomAction;
    commandExecute(&cmd);
}

int main() {
    srand(time(NULL));
    randomCommandExecute();
    return 0;
}