#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeAddOne(int value) {
    printf("Add one: %d\n", value + 1);
}

void executeMultiplyByTwo(int value) {
    printf("Multiply by two: %d\n", value * 2);
}

Strategy strategies[] = { {executeAddOne}, {executeMultiplyByTwo} };

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int randomIndex = rand() % 2;
    strategies[randomIndex].execute(singleton->value);
    return 0;
}