#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    int (*create)();
} Factory;

Factory factory = {getInstance};

// Bridge Pattern Implementation
typedef struct {
    Factory* factory;
    void (*use)();
} Bridge;

void use() {
    Singleton* instance = factory->create();
    printf("Singleton Value: %d\n", instance->value);
}

Bridge bridge = {&factory, use};

int main() {
    srand(time(NULL));
    bridge.use();
    return 0;
}