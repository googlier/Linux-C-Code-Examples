#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedResource = NULL;

static int* getInstance() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (sharedResource == NULL) {
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
    }
    return sharedResource;
}

// Factory Design Pattern
typedef int (*FactoryFunction)(void);

typedef struct {
    FactoryFunction createInstance;
} Factory;

Factory* createFactory(FactoryFunction createInstance) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (factory == NULL) {
        exit(1);
    }
    factory->createInstance = createInstance;
    return factory;
}

int* createSharedResource() {
    return getInstance();
}

int main() {
    srand(time(0));
    Factory* factory = createFactory(createSharedResource);
    int* resource = factory->createInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    free(sharedResource);
    free(factory);
    return 0;
}