#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count] = (Singleton*)malloc(sizeof(Singleton));
        instance[count]->data = rand() % 100;
        count++;
    }
    return instance[0];
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

int createSingletonInstance() {
    return getInstance()->data;
}

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createInstance = createSingletonInstance;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    printf("Random Data via Singleton and Factory Pattern: %d\n", factory->createInstance());
    return 0;
}