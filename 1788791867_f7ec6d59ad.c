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
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int num) {
    printf("Operation A: %d\n", num * 2);
}

void operationB(int num) {
    printf("Operation B: %d\n", num * 3);
}

void executeStrategy(Strategy* strategy, int num) {
    strategy->operation(num);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[2] = {{operationA}, {operationB}};
    executeStrategy(&strategies[rand() % 2], singleton->value);

    return 0;
}