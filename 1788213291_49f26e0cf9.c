#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance[MAX_INSTANCE];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instance[instanceCount].data = data;
        instance[instanceCount].count = 0;
        instanceCount++;
    }
    return instance;
}

// Factory Pattern Implementation
typedef struct {
    Singleton* (*create)(int);
} Factory;

Factory factory = {
    .create = getInstance
};

// Singleton Factory
Singleton* createSingletonInstance(int data) {
    return factory.create(data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Singleton* singletonInstance = createSingletonInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);
    printf("Singleton Count: %d\n", singletonInstance->count);
    return 0;
}