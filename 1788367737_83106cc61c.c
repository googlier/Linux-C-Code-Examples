#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (value != -1) {
        instance.data = value;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createSingleton(int value) {
    getInstance(value);
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createSingleton;
    return factory;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Factory* factory = createFactory();
    factory->create(randomValue);
    printf("Singleton data: %d\n", getInstance(-1)->data);
    free(factory);
    return 0;
}