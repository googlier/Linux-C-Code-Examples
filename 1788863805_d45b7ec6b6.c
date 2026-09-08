#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % SIZE;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(0));
    factory.create();
    printf("Random Value from Singleton: %d\n", getInstance()->value);
    return 0;
}