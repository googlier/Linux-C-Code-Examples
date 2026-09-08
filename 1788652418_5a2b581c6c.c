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

void createInstance(int data) {
    Singleton* instance = getInstance();
    instance->data = data;
}

Factory factory = {createInstance};

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    factory.create(randomData);
    Singleton* instance = getInstance();
    printf("Random data: %d\n", instance->data);
    return 0;
}