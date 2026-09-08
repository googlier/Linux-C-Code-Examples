#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(int);
    void (*print)();
} Factory;

void createSingleton(int data) {
    getInstance(data);
}

void printSingleton() {
    Singleton* instance = getInstance(0);
    printf("Data: %d\n", instance->data);
}

Factory factory = {
    .create = createSingleton,
    .print = printSingleton
};

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    factory.create(randomData);
    factory.print();
    return 0;
}