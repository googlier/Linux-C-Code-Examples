#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
    void (*setData)(int);
    int (*getData)();
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->getInstance = getInstance;
        instance->setData = setData;
        instance->getData = getData;
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    instance->data = data;
}

int getData() {
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    getInstance()->setData(randomNumber);
    printf("Random Number: %d\n", getInstance()->getData());
    return 0;
}