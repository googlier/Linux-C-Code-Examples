#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100; // Random data for demonstration
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    getInstance();
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    factory.create();
    Singleton* instance = getInstance();
    printf("Random Data: %d\n", instance->data);
    return 0;
}