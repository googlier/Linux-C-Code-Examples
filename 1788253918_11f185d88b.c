#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_NUMBER 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        instance.value = rand() % MAX_NUMBER + 1;
    }
    return &instance;
}

// Strategy Design Pattern

typedef struct {
    void (*generateNumber)(void);
} Strategy;

void generateRandomNumber(void) {
    printf("Random Number: %d\n", getInstance()->value);
}

void generateFibonacciNumber(void) {
    static int a = 0, b = 1;
    int temp = a + b;
    a = b;
    b = temp;
    printf("Fibonacci Number: %d\n", a);
}

Strategy strategies[] = {
    {generateRandomNumber},
    {generateFibonacciNumber}
};

// Context Design Pattern

typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* context, int choice) {
    context->strategy = strategies[choice];
}

void executeStrategy(Context* context) {
    context->strategy.generateNumber();
}

int main() {
    srand(time(NULL));

    Context context;

    // Set strategy randomly
    int choice = rand() % 2;
    setStrategy(&context, choice);

    // Execute strategy
    executeStrategy(&context);

    return 0;
}