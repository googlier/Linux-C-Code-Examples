#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(NULL));

    // Using Singleton Design Pattern
    Singleton* instance1 = getInstance();
    instance1->data = rand() % 100;

    Singleton* instance2 = getInstance();
    printf("Data from instance1: %d\n", instance1->data);
    printf("Data from instance2: %d\n", instance2->data);

    // Using Factory Design Pattern
    factory.createInstance();

    return 0;
}