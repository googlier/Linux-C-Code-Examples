#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance(int val) {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].value = val;
        count++;
        return &instances[0];
    }

    return NULL;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)(int);
} Factory;

Factory factory = {
    .createInstance = SingletonGetInstance
};

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void OperationA(int val) {
    printf("Operation A: %d\n", val);
}

void OperationB(int val) {
    printf("Operation B: %d\n", val);
}

Strategy strategies[2] = {
    { .operation = OperationA },
    { .operation = OperationB }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    int value = rand() % 100;

    Strategy* strategy = &strategies[choice];
    factory.createInstance(value);
    strategy->operation(value);

    return 0;
}