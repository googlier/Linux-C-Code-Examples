#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* get_singleton_instance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.data == 0) {
        instance.get_data = &get_singleton_instance->data;
        instance.set_data = &set_singleton_instance->data;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy_a(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategy_b(int value) {
    printf("Executing Strategy B: %d\n", value);
}

Strategy strategies[] = {strategy_a, strategy_b};

// Factory Design Pattern
typedef struct {
    Strategy (*create_strategy)(int);
} StrategyFactory;

StrategyFactory factory = {strategies};

Strategy create_strategy(int choice) {
    return factory.create_strategy(choice);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Strategy strategy = create_strategy(choice);
    strategy.execute(rand() % 100);
    return 0;
}