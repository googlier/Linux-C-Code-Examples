#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100; // Initialize with random data
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* instance = getInstance();
    printf("Strategy A: Data = %d\n", instance->data);
}

void strategyB() {
    Singleton* instance = getInstance();
    printf("Strategy B: Data = %d\n", instance->data * 2);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

int main() {
    srand(time(NULL));
    int choice = rand() % 2; // Randomly choose a strategy
    strategies[choice].execute();
    return 0;
}