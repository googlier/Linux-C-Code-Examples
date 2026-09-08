#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.size = SIZE;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(0));
    factory.create();
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
    return 0;
}