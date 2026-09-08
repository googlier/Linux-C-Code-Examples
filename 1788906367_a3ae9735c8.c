#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.data = value;
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    void (*createInstance)(void);
} Factory;

void createSingletonInstance(void) {
    Singleton* instance = getInstance(42);
    printf("Singleton Data: %d\n", instance->data);
}

Factory factory = {
    .createInstance = createSingletonInstance
};

int main() {
    factory.createInstance();
    return 0;
}