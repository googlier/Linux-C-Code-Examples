#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* get_singleton() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy_a() {
    printf("Executing Strategy A\n");
}

void strategy_b() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategy_a, strategy_b};

void execute_strategy(int index) {
    strategies[index % 2]();
}

int main() {
    srand(time(0));
    Singleton* singleton = get_singleton();
    printf("Singleton Value: %d\n", singleton->value);

    execute_strategy(0);
    execute_strategy(1);

    return 0;
}