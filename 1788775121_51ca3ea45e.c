#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;
void* create_instance(void (*func)()) {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        return (void*)func;
    } else {
        return NULL;
    }
}

// Command Pattern
typedef struct command_t {
    void (*execute)();
} command_t;

void command_execute(command_t *cmd) {
    if (cmd) {
        cmd->execute();
    }
}

void my_command() {
    printf("Executing command\n");
}

int main() {
    srand(time(NULL));

    // Create instance using Singleton Pattern
    void* instance = create_instance(my_command);
    if (instance) {
        command_t cmd = {my_command};
        command_execute(&cmd);
    } else {
        printf("Instance creation failed\n");
    }

    return 0;
}