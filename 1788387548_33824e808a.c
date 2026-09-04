#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        return &instance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int x) {
    printf("Operation A: %d\n", x * 2);
}

void operationB(int x) {
    printf("Operation B: %d\n", x + 5);
}

void executeStrategy(Strategy* strategy, int x) {
    if (strategy != NULL) {
        strategy->operation(x);
    } else {
        printf("No strategy selected\n");
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy strategy;
    if (choice == 0) {
        strategy.operation = operationA;
    } else {
        strategy.operation = operationB;
    }

    Singleton* instance = getInstance();
    if (instance != NULL) {
        executeStrategy(&strategy, 10);
    } else {
        printf("Singleton instance limit reached\n");
    }

    return 0;
}