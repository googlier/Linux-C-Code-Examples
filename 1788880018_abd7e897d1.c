#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static struct Singleton {
    int data;
} *instance = NULL;

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

// Strategy Pattern Implementation
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: Data doubled: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data incremented: %d\n", data + 1);
}

void executeStrategy(Strategy strategy, int data) {
    strategy(data);
}

int main() {
    srand(time(0));

    // Using Singleton Pattern
    struct Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton Data: %d\n", singleton->data);

    // Using Strategy Pattern
    Strategy randomStrategy = rand() % 2 ? strategyA : strategyB;
    executeStrategy(randomStrategy, singleton->data);

    return 0;
}