#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategy1(int value) {
    printf("Strategy 1: %d * 2 = %d\n", value, value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d + 5 = %d\n", value, value + 5);
}

Strategy getStrategy(int choice) {
    switch (choice) {
        case 1:
            return strategy1;
        case 2:
            return strategy2;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    int choice = rand() % 2 + 1;
    Strategy strategy = getStrategy(choice);
    if (strategy) {
        strategy(instance->value);
    } else {
        printf("Invalid strategy choice\n");
    }

    return 0;
}