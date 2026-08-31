#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    time_t t = time(NULL);
    if (instances[0].instance_count == 0 || instances[0].data != t) {
        instances[0].data = t;
        instances[0].instance_count = 1;
        return &instances[0];
    } else {
        instances[0].instance_count++;
        return &instances[0];
    }
}

// Strategy Pattern Implementation
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Executing Operation A\n");
}

void operationB() {
    printf("Executing Operation B\n");
}

Strategy strategies[] = { { operationA }, { operationB } };

// Factory Method Pattern Implementation
typedef struct {
    Strategy* (*createStrategy)();
} Creator;

Strategy* createStrategyA() {
    return &strategies[0];
}

Strategy* createStrategyB() {
    return &strategies[1];
}

Creator creators[] = { { createStrategyA }, { createStrategyB } };

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Creator* creator = &creators[choice];
    Strategy* strategy = creator->createStrategy();
    strategy->operation();
    Singleton* singleton = getInstance();
    printf("Singleton instance count: %d\n", singleton->instance_count);
    return 0;
}