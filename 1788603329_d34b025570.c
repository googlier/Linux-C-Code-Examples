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
    void (*create)(void*);
} Factory;

void createSingleton(void* context) {
    Singleton* instance = getInstance();
    instance->data = rand() % 100;
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));

    factory.create(NULL);

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    return 0;
}