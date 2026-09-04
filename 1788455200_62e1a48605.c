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

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    int randomData = rand() % 100;

    singleton->setData(randomData);
    printf("Random data stored in Singleton: %d\n", singleton->getData());

    return 0;
}