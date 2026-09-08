#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createInstance1(int data) {
    return data * 2;
}

int createInstance2(int data) {
    return data + 10;
}

Factory* getFactoryInstance() {
    static Factory factory;
    factory.create = (data) -> { return data * 2; };
    return &factory;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getSingletonInstance();
    printf("Singleton Data: %d\n", instance->data);

    Factory* factory = getFactoryInstance();
    int data = rand() % 50;
    int result = factory->create(data);
    printf("Factory Result: %d\n", result);

    return 0;
}