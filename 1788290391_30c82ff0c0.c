#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)();
} Command;

typedef struct {
    int value;
    void (*execute)();
} AddCommand;

void executeAddCommand(void* context) {
    AddCommand* cmd = (AddCommand*)context;
    printf("Adding %d to the value: %d\n", cmd->value, getInstance()->data);
    getInstance()->data += cmd->value;
}

Command* createAddCommand(int value) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = executeAddCommand;
    AddCommand* addCmd = (AddCommand*)cmd;
    addCmd->value = value;
    return cmd;
}

int main() {
    srand(time(NULL));

    Command* cmd1 = createAddCommand(10);
    Command* cmd2 = createAddCommand(20);
    Command* cmd3 = createAddCommand(30);

    cmd1->execute(cmd1);
    cmd2->execute(cmd2);
    cmd3->execute(cmd3);

    printf("Final value: %d\n", getInstance()->data);

    free(cmd1);
    free(cmd2);
    free(cmd3);

    return 0;
}