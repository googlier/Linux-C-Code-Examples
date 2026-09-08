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

// Factory Design Pattern
typedef struct {
    void (*generate)();
} Factory;

void generateRandomNumber() {
    printf("Random Number: %d\n", getInstance()->value);
}

Factory factory = {generateRandomNumber};

int main() {
    srand(time(0));
    factory.generate();
    return 0;
}