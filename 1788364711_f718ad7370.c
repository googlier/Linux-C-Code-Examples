#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = newData;
    }
    return instance[0];
}

// Factory Method Pattern Implementation
typedef struct {
    void (*create)();
} FactoryMethod;

void createObject() {
    Singleton* instance = getInstance(42);
    printf("Singleton Data: %d\n", instance->data);
}

void initializeFactory(FactoryMethod* factory) {
    factory->create = createObject;
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    FactoryMethod factory;
    initializeFactory(&factory);

    factory.create();

    return 0;
}