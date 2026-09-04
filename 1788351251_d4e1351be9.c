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

// Command Design Pattern
typedef struct {
    void (*execute)(void);
} Command;

void action() {
    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);
}

Command* createCommand() {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = action;
    return cmd;
}

int main() {
    srand(time(0));
    Command* cmd = createCommand();
    cmd->execute();
    free(cmd);
    return 0;
}