#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
    int (*getData)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.getData = &instance.data;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    void (*create)(int);
} Factory;

void createInstance(int value) {
    Singleton* instance = getInstance();
    *instance->getData() = value;
}

int main() {
    Factory factory = { &createInstance };
    factory.create(42);

    Singleton* instance = getInstance();
    printf("Data: %d\n", *instance->getData());

    return 0;
}