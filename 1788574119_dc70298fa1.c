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

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createInstance(int data) {
    Singleton* instance = getInstance();
    instance->data = data;
    return 0;
}

int main() {
    srand(time(NULL));

    Factory factory = {createInstance};

    int randomData = rand() % 100;
    factory.create(randomData);

    Singleton* instance = getInstance();
    printf("Random data: %d\n", instance->data);

    return 0;
}