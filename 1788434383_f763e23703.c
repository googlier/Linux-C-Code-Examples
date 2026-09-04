#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createProductA() {
    Singleton* instance = getInstance();
    instance->value = rand() % MAX;
}

Factory factory = {createProductA};

int main() {
    srand(time(NULL));
    factory.create();
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
    return 0;
}