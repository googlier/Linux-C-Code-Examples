#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Factory Method
typedef struct {
    void (*execute)(void);
} Command;

Command* create_command(int type) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    switch (type) {
        case 1:
            cmd->execute = (void(*)())printf("Executing Command 1\n");
            break;
        case 2:
            cmd->execute = (void(*)())printf("Executing Command 2\n");
            break;
        default:
            cmd->execute = (void(*)())printf("Invalid Command\n");
            break;
    }
    return cmd;
}

int main() {
    srand(time(NULL));
    int command_type = rand() % 3 + 1;
    Command* cmd = create_command(command_type);
    cmd->execute();
    free(cmd);
    return 0;
}