#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
        }
        instance->data = data;
        instance_count++;
    }
    return instance;
}

// Factory design pattern
typedef struct {
    void (*createInstance)(int);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getSingletonInstance;
    return factory;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Factory* factory = createFactory();
    Singleton* instance = factory->createInstance(randomData);

    printf("Singleton data: %d\n", instance->data);

    free(factory);
    if (instance_count == 1) {
        free(instance);
    }

    return 0;
}