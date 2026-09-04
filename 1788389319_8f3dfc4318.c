#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
int instance_count = 0;
int *singleton_instance = NULL;

int* get_singleton_instance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        if (singleton_instance == NULL) {
            singleton_instance = (int*)malloc(sizeof(int));
            *singleton_instance = rand() % 100;
        }
    }
    return singleton_instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operation_a() {
    printf("Operation A\n");
}

void operation_b() {
    printf("Operation B\n");
}

Strategy strategies[] = {operation_a, operation_b};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Factory Design Pattern
typedef struct {
    Strategy* (*create_strategy)();
} Factory;

Factory factory = {strategies[rand() % strategy_count]};

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void command_execute() {
    factory.create_strategy();
}

int main() {
    srand(time(NULL));

    int *singleton = get_singleton_instance();
    printf("Singleton Value: %d\n", *singleton);

    Command command = {command_execute};
    command.execute();

    return 0;
}