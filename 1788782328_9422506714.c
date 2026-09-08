#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
static void* singleton_instance = NULL;

void* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        if (singleton_instance != NULL) {
            *(int*)singleton_instance = 42;
        }
    }
    return singleton_instance;
}

void free_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

// Strategy Design Pattern
typedef void (*StrategyFunc)(int);

void strategy_a(int value) {
    printf("Strategy A: %d\n", value);
}

void strategy_b(int value) {
    printf("Strategy B: %d\n", value);
}

StrategyFunc strategy_selector(int option) {
    if (option == 1) {
        return strategy_a;
    } else if (option == 2) {
        return strategy_b;
    } else {
        return NULL;
    }
}

// Main function to demonstrate the usage
int main() {
    // Create Singleton instance
    int* singleton_value = (int*)get_singleton_instance();
    printf("Singleton Value: %d\n", *singleton_value);

    // Use Strategy Pattern
    StrategyFunc strategy = strategy_selector(rand() % 2 + 1);
    if (strategy != NULL) {
        strategy(*singleton_value);
    } else {
        printf("Invalid strategy option\n");
    }

    // Free Singleton instance
    free_singleton_instance();

    return 0;
}