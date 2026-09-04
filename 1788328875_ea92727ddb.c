#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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
        instance->data = 0;
        instance->getInstance = getInstance;
        instance->setData = setData;
        instance->getData = getData;
    }
    return instance;
}

void setData(int value) {
    instance->data = value;
}

int getData() {
    return instance->data;
}

void* (*patternFunc)() = NULL;

void initializePattern() {
    patternFunc = getInstance;
}

void printSingletonData() {
    struct Singleton* singleton = (struct Singleton*)patternFunc();
    printf("Singleton Data: %d\n", singleton->getData());
}

int main() {
    srand(time(NULL));

    initializePattern();

    setData(rand() % 100);

    printSingletonData();

    return 0;
}