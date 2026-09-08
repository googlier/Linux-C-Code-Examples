#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory design pattern implementation
typedef struct {
    int (*create)(int);
} Factory;

int createInstance(int data) {
    getInstance()->data = data;
    return 0;
}

Factory factory = {createInstance};

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    factory.create(data);
    printf("Data: %d\n", getInstance()->data);
    return 0;
}