#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

Strategy strategyA = {operationA};
Strategy strategyB = {operationB};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategy = (rand() % 2 == 0) ? &strategyA : &strategyB;
    strategy->operation();

    return 0;
}