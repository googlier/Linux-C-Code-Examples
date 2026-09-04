#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance[instance_count].instance_count = instance_count;
        instance[instance_count].data = rand() % 100;
        instance_count++;
    }
    return &instance[0];
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

int createSingletonInstance() {
    return getInstance()->data;
}

Factory factory = {createSingletonInstance};

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int strategyOne(int x) {
    return x * 2;
}

int strategyTwo(int x) {
    return x + 5;
}

Strategy strategies[2] = {strategyOne, strategyTwo};

// Command Design Pattern
typedef struct {
    int value;
    Strategy* strategy;
    int (*executeCommand)();
} Command;

int executeCommandWrapper(Command* cmd) {
    return cmd->strategy->execute(cmd->value);
}

Command command = {42, &strategies[1], executeCommandWrapper};

int main() {
    srand(time(NULL));
    int singletonData = getInstance()->data;
    printf("Singleton Data: %d\n", singletonData);

    int result = command.executeCommand(&command);
    printf("Command Result: %d\n", result);

    return 0;
}