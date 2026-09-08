#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE(type, instance_name) ((type*)instance_name)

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
    void (*operation)(int);
} Strategy;

void operationA(int data) {
    printf("Operation A: %d\n", data);
}

void operationB(int data) {
    printf("Operation B: %d\n", data);
}

void operationC(int data) {
    printf("Operation C: %d\n", data);
}

Strategy strategies[] = {operationA, operationB, operationC};
int strategyIndex = 0;

void setStrategy(int index) {
    strategyIndex = index % 3;
}

void executeStrategy(int data) {
    strategies[strategyIndex](data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    setStrategy(rand() % 3);
    executeStrategy(singleton->data);

    return 0;
}