#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(void);
    void (*setValue)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->getValue = getValue;
        instance->setValue = setValue;
    }
    return instance;
}

int getValue() {
    return instance->data;
}

void setValue(int value) {
    instance->data = value;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = create;
    return factory;
}

void create() {
    printf("Object created\n");
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* mySingleton = getInstance();
    mySingleton->setValue(randomValue);
    printf("Singleton value: %d\n", mySingleton->getValue());

    Factory* myFactory = createFactory();
    myFactory->create();

    return 0;
}