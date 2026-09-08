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
    int (*createInstance)()();
} Factory;

int createSingletonInstance() {
    return getInstance()->data;
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(NULL));
    printf("Singleton Data: %d\n", getInstance()->data);
    printf("Factory Singleton Data: %d\n", factory.createInstance()());
    return 0;
}