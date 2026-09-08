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

void add(int x) {
    printf("Adding: %d\n", x);
}

void multiply(int x) {
    printf("Multiplying: %d\n", x);
}

Strategy strategies[] = { {add}, {multiply} };
int strategyCount = 2;

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int strategyIndex = rand() % strategyCount;
    strategies[strategyIndex].execute(singleton->value);

    return 0;
}