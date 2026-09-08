#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
int object_count = 0;
int* shared_resource = NULL;

void* get_instance() {
    if (object_count < MAX_OBJECTS) {
        if (shared_resource == NULL) {
            shared_resource = (int*)malloc(sizeof(int));
            *shared_resource = rand() % 100;
            object_count++;
        }
        return shared_resource;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void execute_strategyA() {
    printf("Executing Strategy A\n");
}

void execute_strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {execute_strategyA, execute_strategyB};
int current_strategy = 0;

void set_strategy(int strategy) {
    current_strategy = strategy % 2;
}

void execute_current_strategy() {
    strategies[current_strategy]();
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    int* instance = (int*)get_instance();
    if (instance != NULL) {
        printf("Shared Resource: %d\n", *instance);
    } else {
        printf("Failed to get instance\n");
    }

    // Strategy Pattern Usage
    set_strategy(rand() % 2);
    execute_current_strategy();

    return 0;
}