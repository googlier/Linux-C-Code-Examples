#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*createInstance)(int);
} Factory;

int createSingletonInstance(int value) {
    return getInstance(value)->data;
}

Factory factory = {createSingletonInstance};

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeStrategy(int value) {
    printf("Strategy executed with value: %d\n", value);
}

Strategy strategy = {executeStrategy};

// Main function to demonstrate the usage
int main() {
    srand(time(NULL));

    // Using Singleton Design Pattern
    Singleton *singletonInstance = getInstance(42);
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Using Factory Method Design Pattern
    int factoryValue = factory.createInstance(100);
    printf("Factory Method Value: %d\n", factoryValue);

    // Using Strategy Design Pattern
    strategy.execute(singletonInstance->data);

    return 0;
}