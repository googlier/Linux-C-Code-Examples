#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int instance_count;
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    int instance_id = rand() % MAX_INSTANCES;
    if (instances[instance_id].instance_count == 0) {
        instances[instance_id].instance_count = 1;
        instances[instance_id].data = rand() % 100;
    }
    return &instances[instance_id];
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    static Factory factory;
    factory.createInstance = getInstance;
    return &factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    Singleton* instance = factory->createInstance();
    printf("Data: %d\n", instance->data);
    return 0;
}