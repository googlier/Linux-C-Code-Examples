#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static int* instances[MAX_INSTANCES] = {NULL};

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instances[instance_count] = malloc(sizeof(int));
        *instances[instance_count] = rand() % 100;
        instance_count++;
        return instances[instance_count - 1];
    } else {
        return NULL;
    }
}

// Strategy Pattern
typedef struct {
    int (*strategy)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategy_add = {add};
Strategy strategy_subtract = {subtract};

// Command Pattern
typedef struct {
    int a, b;
    Strategy* strategy;
    int (*execute)(int, int);
} Command;

int executeCommand(Command* cmd) {
    return cmd->execute(cmd->a, cmd->b);
}

int main() {
    srand(time(NULL));

    int* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton value: %d\n", *singleton);
    } else {
        printf("Cannot create more instances\n");
    }

    Command cmd;
    cmd.a = rand() % 100;
    cmd.b = rand() % 100;
    cmd.strategy = &strategy_add;
    cmd.execute = executeCommand;

    int result = executeCommand(&cmd);
    printf("Addition result: %d\n", result);

    cmd.strategy = &strategy_subtract;
    result = executeCommand(&cmd);
    printf("Subtraction result: %d\n", result);

    return 0;
}