#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createRandomNumber() {
    printf("Random Number: %d\n", getInstance()->value);
}

Factory factory = {createRandomNumber};

int main() {
    srand(time(NULL));
    factory.create();
    return 0;
}