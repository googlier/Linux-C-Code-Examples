#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data / 2);
}

void strategy3(int data) {
    printf("Strategy 3: %d\n", data + 10);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int data;
} Context;

void executeStrategy(Context* context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern
    Strategy strategies[] = {strategy1, strategy2, strategy3};
    int strategyIndex = rand() % 3;
    Strategy* currentStrategy = &strategies[strategyIndex];

    // Context Pattern
    Context context = {currentStrategy, singleton->data};
    executeStrategy(&context);

    return 0;
}