#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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
    int value = rand() % 100;

    struct Singleton* s = getInstance();
    s->setData(value);
    printf("Data: %d\n", s->getData());

    return 0;
}