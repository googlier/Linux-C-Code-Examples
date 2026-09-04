#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)(void);
} Creator;

void createSingletonInstance() {
    getSingletonInstance();
}

Creator* createFactory() {
    Creator* factory = (Creator*)malloc(sizeof(Creator));
    factory->createInstance = createSingletonInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    Creator* factory = createFactory();
    factory->createInstance();
    factory->createInstance();

    Singleton* instance1 = getSingletonInstance();
    Singleton* instance2 = getSingletonInstance();

    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);

    free(factory);
    free(instance);

    return 0;
}