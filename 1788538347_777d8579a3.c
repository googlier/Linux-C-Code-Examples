#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + value);
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Create Strategy instances
    Strategy strategies[2];
    strategies[0].execute = strategyA;
    strategies[1].execute = strategyB;

    // Execute strategies randomly
    for (int i = 0; i < 5; i++) {
        int index = rand() % 2;
        strategies[index].execute(singleton->data);
    }

    return 0;
}