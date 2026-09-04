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

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

// Problem: Generate a random number between 1 and 100 and ensure it's unique
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Generated unique number: %d\n", singleton->data);
    factory.createInstance();
    return 0;
}