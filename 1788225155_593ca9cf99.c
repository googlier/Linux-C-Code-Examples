#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int first_time = 1;
    if (first_time) {
        instance.value = rand() % 100;
        instance.instance_count = 0;
        first_time = 0;
    }
    instance.instance_count++;
    if (instance.instance_count > MAX_INSTANCES) {
        printf("Cannot create more instances of Singleton\n");
        exit(1);
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

Factory* getFactory() {
    static Factory factory;
    static int first_time = 1;
    if (first_time) {
        factory.createInstance = createSingletonInstance;
        first_time = 0;
    }
    return &factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    factory->createInstance();
    factory->createInstance();
    factory->createInstance();
    return 0;
}