#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand();
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

int main() {
    srand(time(NULL));
    Singleton* instance = factory.createInstance();
    printf("Random Data: %d\n", instance->data);
    return 0;
}