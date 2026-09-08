#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count].id = rand() % 100;
        count++;
        return &instance[0];
    } else {
        return NULL;
    }
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void turnOn() {
    printf("Light is on\n");
}

void turnOff() {
    printf("Light is off\n");
}

Command* createCommand(char* action) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    if (action == NULL) {
        return NULL;
    }
    if (strcmp(action, "on") == 0) {
        cmd->execute = turnOn;
    } else if (strcmp(action, "off") == 0) {
        cmd->execute = turnOff;
    } else {
        free(cmd);
        return NULL;
    }
    return cmd;
}

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(NULL));

    Singleton* light = getInstance();
    if (light != NULL) {
        printf("Light ID: %d\n", light->id);
    }

    Command* cmd = createCommand("on");
    if (cmd != NULL) {
        executeCommand(cmd);
        free(cmd);
    }

    cmd = createCommand("off");
    if (cmd != NULL) {
        executeCommand(cmd);
        free(cmd);
    }

    return 0;
}