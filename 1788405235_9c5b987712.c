#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

void* singleton_new(void) {
    if (instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    instance_count++;
    return malloc(sizeof(int));
}

void singleton_delete(void* instance) {
    free(instance);
    instance_count--;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void print_hello(void) {
    printf("Hello, World!\n");
}

Command* create_command(void (*execute)(void)) {
    Command* cmd = malloc(sizeof(Command));
    cmd->execute = execute;
    return cmd;
}

void execute_command(Command* cmd) {
    if (cmd) {
        cmd->execute();
    }
}

int main() {
    srand(time(NULL));

    // Create Singleton Instance
    void* singleton_instance = singleton_new();
    if (singleton_instance == NULL) {
        printf("Failed to create singleton instance\n");
        return 1;
    }

    // Create Command
    Command* command = create_command(print_hello);
    if (command == NULL) {
        printf("Failed to create command\n");
        singleton_delete(singleton_instance);
        return 1;
    }

    // Execute Command
    execute_command(command);

    // Clean up
    execute_command(NULL); // Command pointer is not needed after execution
    singleton_delete(singleton_instance);

    return 0;
}