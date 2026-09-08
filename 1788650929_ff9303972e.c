#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX_NUM;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {getInstance};

int main() {
    srand(time(0));

    Singleton* instance = factory.createInstance();
    printf("Random Number: %d\n", instance->value);

    return 0;
}