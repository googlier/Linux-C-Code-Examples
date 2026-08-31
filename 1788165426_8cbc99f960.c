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
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} FactoryMethod;

int createInstance(int value) {
    return value;
}

FactoryMethod factory = {createInstance};

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    
    int value = factory.create(42);
    printf("Factory created value: %d\n", value);
    
    return 0;
}