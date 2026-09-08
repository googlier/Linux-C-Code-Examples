#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int first_call = 1;
    if (first_call) {
        first_call = 0;
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = 0;
    }
    instance->instance_count++;
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)();
    void (*useInstance)();
} FactoryMethod;

void createSingletonInstance() {
    getInstance();
}

void useSingletonInstance() {
    Singleton* instance = getInstance();
    printf("Singleton instance data: %d, instance count: %d\n", instance->data, instance->instance_count);
}

FactoryMethod* getFactoryMethod() {
    static FactoryMethod* factory = NULL;
    static int first_call = 1;
    if (first_call) {
        first_call = 0;
        factory = (FactoryMethod*)malloc(sizeof(FactoryMethod));
        factory->createInstance = createSingletonInstance;
        factory->useInstance = useSingletonInstance;
    }
    return factory;
}

int main() {
    srand(time(0));

    FactoryMethod* factory = getFactoryMethod();
    factory->createInstance();

    factory->useInstance();

    return 0;
}