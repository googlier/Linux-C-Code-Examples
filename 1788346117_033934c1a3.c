#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*getData)(struct Singleton *);
    void (*setData)(struct Singleton *, int);
} Singleton;

Singleton *singletonInstance = NULL;

Singleton* getInstance() {
    if(singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = 0;
        singletonInstance->getData = getData;
        singletonInstance->setData = setData;
    }
    return singletonInstance;
}

int getData(Singleton *instance) {
    return instance->data;
}

void setData(Singleton *instance, int newData) {
    instance->data = newData;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    instance->setData(instance, rand() % 100);
    printf("Random number generated: %d\n", instance->getData(instance));
    return 0;
}