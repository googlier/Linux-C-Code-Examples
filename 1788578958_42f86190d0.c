#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.data = value;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createSingleton(int value) {
    return getInstance(value)->data;
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    // Using Singleton and Factory Design Patterns
    Singleton* singletonInstance = getInstance(randomValue);
    int result = factory.create(randomValue);

    printf("Random Value: %d\n", randomValue);
    printf("Singleton Data: %d\n", singletonInstance->data);
    printf("Factory Created Data: %d\n", result);

    return 0;
}