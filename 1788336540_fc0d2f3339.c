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

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    printf("Creating Singleton Instance\n");
}

Factory factory = {createSingletonInstance};

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

void displayUpdate(int data) {
    printf("Data Updated: %d\n", data);
}

Observer observer = {displayUpdate};

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    factory.createInstance();
    observer.update(singletonInstance->data);
    return 0;
}