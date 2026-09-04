#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

// Observer Pattern
typedef struct {
    void (*update)(int);
} Observer;

void notifyObservers(int data) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = (void (*)(int))printf;
    observer->update(data);
    free(observer);
}

int main() {
    srand(time(NULL));

    Factory* factoryInstance = &factory;
    factoryInstance->createInstance();

    Singleton* singletonInstance = getInstance();
    notifyObservers(singletonInstance->data);

    return 0;
}