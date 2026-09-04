#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance() {
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES && instance[instanceCount] == NULL) {
        instance[instanceCount] = (Singleton*)malloc(sizeof(Singleton));
        instance[instanceCount]->data = rand() % 100;
        instanceCount++;
    }
    return instance[0];
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int data) {
    printf("Operation A: %d\n", data);
}

void operationB(int data) {
    printf("Operation B: %d\n", data);
}

Strategy strategies[2] = {
    {operationA},
    {operationB}
};

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    return &strategies[0];
}

Strategy* createStrategyB(int data) {
    return &strategies[1];
}

Factory factories[2] = {
    {createStrategyA},
    {createStrategyB}
};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int choice = rand() % 2;
    Strategy* strategy = factories[choice](singleton->data);
    strategy->operation(singleton->data);

    return 0;
}