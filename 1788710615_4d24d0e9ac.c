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
    void (*method)(void);
} FactoryMethod;

void methodA() {
    Singleton* instance = getInstance();
    printf("Data from Singleton: %d\n", instance->data);
}

void methodB() {
    printf("Hello from method B\n");
}

FactoryMethod factoryMethods[2] = {methodA, methodB};

void factoryMethod(int index) {
    factoryMethods[index]();
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    factoryMethod(choice);
    return 0;
}