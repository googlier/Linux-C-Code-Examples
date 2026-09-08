#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createInstance(int value) {
    return value;
}

Factory* getFactory() {
    static Factory factory = {createInstance};
    return &factory;
}

int main() {
    srand(time(NULL));

    // Generate a random number
    int randomNumber = rand() % 100;

    // Create an instance using Factory Method
    Factory* factory = getFactory();
    int instanceValue = factory->create(randomNumber);

    // Use Singleton
    Singleton* singleton = getInstance();
    singleton->value = instanceValue;

    printf("Random Number: %d\n", singleton->value);

    return 0;
}