#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

// Command Pattern Implementation
typedef struct Command {
    void (*execute)(struct Command*);
    void (*undo)(struct Command*);
} Command;

void printCommand(struct Command* cmd) {
    printf("Printing command data\n");
}

void undoPrintCommand(struct Command* cmd) {
    printf("Undoing print command\n");
}

Command* createPrintCommand() {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = printCommand;
    cmd->undo = undoPrintCommand;
    return cmd;
}

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute(cmd);
    }
}

void undoCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->undo(cmd);
    }
}

int main() {
    srand(time(0));

    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Command* cmd = createPrintCommand();
    executeCommand(cmd);

    undoCommand(cmd);
    freeCommand(cmd);
    freeInstance();

    return 0;
}