#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;

void* create_singleton_instance(void (*init_func)()) {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        init_func();
        return (void*)1;
    }
    return (void*)0;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

void execute_strategy(Strategy strategy) {
    strategy();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    void* instance = create_singleton_instance(NULL);
    if (instance) {
        printf("Singleton instance created\n");
    } else {
        printf("Singleton instance already exists\n");
    }

    // Strategy Pattern Usage
    Strategy strategy_set[] = {strategy1, strategy2};
    int random_strategy = rand() % 2;
    execute_strategy(strategy_set[random_strategy]);

    return 0;
}