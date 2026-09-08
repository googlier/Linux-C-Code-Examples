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
    Singleton* instance = getInstance();
    printf("Strategy A: Data = %d\n", instance->data);
}

void operationB() {
    Singleton* instance = getInstance();
    printf("Strategy B: Data = %d\n", instance->data);
}

Strategy strategies[] = { {operationA}, {operationB} };

int main() {
    srand(time(NULL));
    Strategy* strategy = &strategies[rand() % 2];
    strategy->operation();
    return 0;
}