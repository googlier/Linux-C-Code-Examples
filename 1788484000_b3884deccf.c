#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createSingleton(int* data) {
    Singleton* instance = getInstance();
    *data = instance->data;
}

Factory* getFactory() {
    static Factory factory = {createSingleton};
    return &factory;
}

int main() {
    Factory* factory = getFactory();
    int data;
    factory->create(&data);
    printf("Random Data: %d\n", data);
    return 0;
}