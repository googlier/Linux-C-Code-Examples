#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static struct Singleton {
    int value;
    int instances;
} *instance = NULL;

struct Singleton* getSingleton(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
        instance->instances = 0;
    } else if (instance->instances >= MAX_INSTANCES) {
        printf("Maximum instances reached\n");
        return NULL;
    } else {
        instance->instances++;
    }
    return instance;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void printHello(void) {
    printf("Hello, World!\n");
}

Command* createCommand(void (*execute)(void)) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = execute;
    return cmd;
}

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    struct Singleton* singleton = getSingleton(value);
    if (singleton != NULL) {
        printf("Singleton value: %d\n", singleton->value);
    }

    Command* cmd = createCommand(printHello);
    executeCommand(cmd);

    return 0;
}