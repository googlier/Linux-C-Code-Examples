#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int* (*getData)(struct Singleton*);
    void (*setData)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = 0;
        instance.getData = (int* (*)(struct Singleton*)) &getData;
        instance.setData = (void (*)(struct Singleton*, int)) &setData;
        initialized = 1;
    }

    return &instance;
}

int* getData(Singleton* instance) {
    return &instance->data;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

// Problem: Implement a function to generate a random number between 1 and 100
void generateRandomNumber() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    Singleton* instance = getInstance();
    instance->setData(instance, randomNumber);
    printf("Random Number: %d\n", *instance->getData(instance));
}

int main() {
    generateRandomNumber();
    return 0;
}