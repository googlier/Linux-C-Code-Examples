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

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createSingleton(Factory* factory, int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

int main() {
    srand(time(0));

    Factory factory = {createSingleton};

    int randomValue = rand() % 100;
    factory.create(&factory, randomValue);

    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);

    return 0;
}