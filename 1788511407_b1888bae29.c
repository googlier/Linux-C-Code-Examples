#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
    struct Singleton* (*getInstance)(void);
    void (*setData)(int);
    int (*getData)(void);
};

struct Singleton* getInstance(void) {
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

int getData(void) {
    return instance->data;
}

// Singleton end

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    struct Singleton* singleton = getInstance();
    singleton->setData(randomValue);
    printf("Random value: %d\n", singleton->getData());

    return 0;
}