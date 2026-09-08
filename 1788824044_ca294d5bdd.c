#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*setData)(struct Singleton*, int);
    int (*getData)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.setData = &setData;
        instance.getData = &getData;
        initialized = 1;
    }
    return &instance;
}

int setData(Singleton* instance, int value) {
    instance->data = value;
    return instance->data;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate and print a random number between 1 and 100

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int randomNumber = singleton->setData(singleton, rand() % 100 + 1);
    printf("Random Number: %d\n", singleton->getData(singleton));
    return 0;
}