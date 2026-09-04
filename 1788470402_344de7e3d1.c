#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createInt(int value) {
    getInstance()->value = value;
}

Factory factory = {createInt};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    factory.create(randomValue);
    printf("Random value: %d\n", getInstance()->value);

    return 0;
}