#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.data = value;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)(int value);
} Factory;

void createInstance(int value) {
    Singleton* singleton = getInstance(value);
    printf("Singleton data: %d\n", singleton->data);
}

Factory factory = { .createInstance = createInstance };

int main() {
    srand(time(0));
    int randomValue = rand() % 1000;

    factory.createInstance(randomValue);

    return 0;
}